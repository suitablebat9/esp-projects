#include <Wire.h>
#include <ESP32Servo.h>

#define I2C_SDA 22
#define I2C_SCL 23

#define SERVO_PIN 21

#define MPU6050_ADDR 0x68
#define AS5600_ADDR  0x36


const float SERVO_MIN_ANGLE = 20.0;
const float SERVO_MAX_ANGLE = 160.0;

const float DEFAULT_SERVO_ANGLE = 90.0;

const float SERVO_SPEED_DPS = 30.0;

// Ignore tiny errors from the encoder.
const float SERVO_DEADBAND = 0.8;

// How often the servo position is updated.
const uint32_t SERVO_UPDATE_MS = 10;

// Gyro range:
// 0 = +/-250 deg/s
// 1 = +/-500 deg/s
// 2 = +/-1000 deg/s
// 3 = +/-2000 deg/s
const uint8_t GYRO_RANGE = 1;

// Accelerometer range:
// 0 = +/-2g
// 1 = +/-4g
// 2 = +/-8g
// 3 = +/-16g
const uint8_t ACCEL_RANGE = 0;

// Complementary filter.
// Higher = trust gyro more.
// Lower = trust accelerometer more.
const float FILTER_ALPHA = 0.98;

const float ACCEL_MIN_G = 0.75;
const float ACCEL_MAX_G = 1.25;

const float MOTION_FILTER_ALPHA = 0.995;

//   0 = pitch calculated around X axis
//   1 = pitch calculated around Y axis
// If pitch moves backwards, use PITCH_SIGN = -1.0
#define PITCH_AXIS 0
const float PITCH_SIGN = 1.0;

const bool DEBUG_SERIAL = true;

Servo servo;

float gyroXOffset = 0;
float gyroYOffset = 0;
float gyroZOffset = 0;

float pitch = 0;
float initialPitch = 0;

float targetServoAngle = 90;
float commandedServoAngle = 90;

float encoderZero = 0;

uint32_t lastIMUTime = 0;
uint32_t lastServoTime = 0;
uint32_t lastPrintTime = 0;

void mpuWrite(uint8_t reg, uint8_t value)
{
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

void mpuRead(uint8_t reg, uint8_t *buffer, uint8_t length)
{
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(reg);
  Wire.endTransmission(false);

  Wire.requestFrom(MPU6050_ADDR, length);

  for (uint8_t i = 0; i < length; i++)
  {
    if (Wire.available())
      buffer[i] = Wire.read();
  }
}

void setupMPU6050()
{
  mpuWrite(0x6B, 0x00);

  delay(100);

  mpuWrite(0x1A, 0x03);

  mpuWrite(0x19, 0x04);

  mpuWrite(0x1C, ACCEL_RANGE << 3);

  mpuWrite(0x1B, GYRO_RANGE << 3);
}

void readMPU6050(
  float &ax,
  float &ay,
  float &az,
  float &gx,
  float &gy,
  float &gz
)
{
  uint8_t data[14];

  mpuRead(0x3B, data, 14);

  int16_t rawAx = ((int16_t)data[0] << 8) | data[1];
  int16_t rawAy = ((int16_t)data[2] << 8) | data[3];
  int16_t rawAz = ((int16_t)data[4] << 8) | data[5];

  int16_t rawGx = ((int16_t)data[8] << 8) | data[9];
  int16_t rawGy = ((int16_t)data[10] << 8) | data[11];
  int16_t rawGz = ((int16_t)data[12] << 8) | data[13];

  float accelScale;

  switch (ACCEL_RANGE)
  {
    case 0:
      accelScale = 16384.0;
      break;

    case 1:
      accelScale = 8192.0;
      break;

    case 2:
      accelScale = 4096.0;
      break;

    default:
      accelScale = 2048.0;
      break;
  }

  float gyroScale;

  switch (GYRO_RANGE)
  {
    case 0:
      gyroScale = 131.0;
      break;

    case 1:
      gyroScale = 65.5;
      break;

    case 2:
      gyroScale = 32.8;
      break;

    default:
      gyroScale = 16.4;
      break;
  }

  ax = rawAx / accelScale;
  ay = rawAy / accelScale;
  az = rawAz / accelScale;

  gx = rawGx / gyroScale;
  gy = rawGy / gyroScale;
  gz = rawGz / gyroScale;

  // Remove gyro bias
  gx -= gyroXOffset;
  gy -= gyroYOffset;
  gz -= gyroZOffset;
}

void calibrateGyro()
{
  Serial.println("Keep MPU6050 completely still...");
  delay(1000);

  const int samples = 1000;

  float sx = 0;
  float sy = 0;
  float sz = 0;

  for (int i = 0; i < samples; i++)
  {
    float ax, ay, az;
    float gx, gy, gz;

    readMPU6050(ax, ay, az, gx, gy, gz);

    sx += gx;
    sy += gy;
    sz += gz;

    delay(2);
  }

  gyroXOffset = sx / samples;
  gyroYOffset = sy / samples;
  gyroZOffset = sz / samples;

  Serial.println("Gyro calibration complete.");

  Serial.print("GX offset: ");
  Serial.println(gyroXOffset);

  Serial.print("GY offset: ");
  Serial.println(gyroYOffset);

  Serial.print("GZ offset: ");
  Serial.println(gyroZOffset);
}

float calculateAccelPitch(float ax, float ay, float az)
{
  float result;

#if PITCH_AXIS == 0

  // Rotation around X axis
  result = atan2(ay, sqrt(ax * ax + az * az)) * 180.0 / PI;

#else

  // Rotation around Y axis
  result = atan2(-ax, sqrt(ay * ay + az * az)) * 180.0 / PI;

#endif

  return result * PITCH_SIGN;
}

void updatePitch()
{
  float ax, ay, az;
  float gx, gy, gz;

  readMPU6050(ax, ay, az, gx, gy, gz);

  uint32_t now = micros();

  if (lastIMUTime == 0)
  {
    lastIMUTime = now;
    return;
  }

  float dt = (now - lastIMUTime) / 1000000.0;
  lastIMUTime = now;

  if (dt <= 0 || dt > 0.1)
    return;

  float accelPitch = calculateAccelPitch(ax, ay, az);

  float totalAccel = sqrt(
    ax * ax +
    ay * ay +
    az * az
  );

  bool highAcceleration =
    totalAccel < ACCEL_MIN_G ||
    totalAccel > ACCEL_MAX_G;

  float gyroRate;

#if PITCH_AXIS == 0
  gyroRate = gx;
#else
  gyroRate = gy;
#endif

  gyroRate *= PITCH_SIGN;

  float gyroPitch = pitch + gyroRate * dt;

  float alpha;

  if (highAcceleration)
    alpha = MOTION_FILTER_ALPHA;
  else
    alpha = FILTER_ALPHA;

  pitch =
    alpha * gyroPitch +
    (1.0 - alpha) * accelPitch;
}

uint16_t readAS5600Raw()
{
  Wire.beginTransmission(AS5600_ADDR);
  Wire.write(0x0C); // RAW ANGLE MSB
  Wire.endTransmission(false);

  Wire.requestFrom(AS5600_ADDR, 2);

  if (Wire.available() < 2)
    return 0;

  uint8_t highByte = Wire.read();
  uint8_t lowByte = Wire.read();

  return ((uint16_t)highByte << 8 | lowByte) & 0x0FFF;
}

float readAS5600Degrees()
{
  uint16_t raw = readAS5600Raw();

  return (raw * 360.0) / 4096.0;
}

float angleDifference(float target, float current)
{
  float difference = target - current;

  while (difference > 180.0)
    difference -= 360.0;

  while (difference < -180.0)
    difference += 360.0;

  return difference;
}

// If it moves backwards, change ENCODER_DIRECTION to -1.0
const float ENCODER_DIRECTION = 1.0;

float encoderToServoAngle(float encoderAngle)
{
  float angle =
    angleDifference(
      encoderAngle,
      encoderZero
    ) * ENCODER_DIRECTION;

  return angle;
}

void updateServoTarget()
{
  float pitchChange = pitch - initialPitch;

  float requestedAngle =
    DEFAULT_SERVO_ANGLE + pitchChange;

  requestedAngle =
    constrain(
      requestedAngle,
      SERVO_MIN_ANGLE,
      SERVO_MAX_ANGLE
    );

  targetServoAngle = requestedAngle;
}

void updateServo()
{
  uint32_t now = millis();

  if (now - lastServoTime < SERVO_UPDATE_MS)
    return;

  float dt =
    (now - lastServoTime) / 1000.0;

  lastServoTime = now;

  float encoderAngle = readAS5600Degrees();

  float actualServoAngle =
    encoderToServoAngle(encoderAngle);


  float error =
    targetServoAngle -
    actualServoAngle;


  if (fabs(error) < SERVO_DEADBAND)
  {
    return;
  }


  float maxMovement =
    SERVO_SPEED_DPS * dt;


  if (error > 0)
  {
    commandedServoAngle +=
      min(error, maxMovement);
  }
  else
  {
    commandedServoAngle +=
      max(error, -maxMovement);
  }

  commandedServoAngle =
    constrain(
      commandedServoAngle,
      SERVO_MIN_ANGLE,
      SERVO_MAX_ANGLE
    );

  servo.write(
    (int)round(commandedServoAngle)
  );
}

void setup()
{
  Serial.begin(115200);

  delay(1000);

  Serial.println();
  Serial.println("==============================");
  Serial.println("ESP32-C6 Pitch Servo System");
  Serial.println("==============================");

  Wire.begin(
    I2C_SDA,
    I2C_SCL
  );

  Wire.setClock(400000);

  setupMPU6050();

  servo.setPeriodHertz(50);

  servo.attach(
    SERVO_PIN,
    500,
    2500
  );

  float encoderAngle =
    readAS5600Degrees();

  Serial.print("AS5600 initial angle: ");
  Serial.println(encoderAngle);

  encoderZero = encoderAngle;

  targetServoAngle =
    DEFAULT_SERVO_ANGLE;

  commandedServoAngle =
    DEFAULT_SERVO_ANGLE;

  servo.write(
    (int)DEFAULT_SERVO_ANGLE
  );

  delay(1000);

  calibrateGyro();

  Serial.println("Establishing initial pitch...");

  float pitchSum = 0;

  for (int i = 0; i < 100; i++)
  {
    updatePitch();

    pitchSum += pitch;

    delay(10);
  }

  initialPitch =
    pitchSum / 100.0;

  pitch =
    initialPitch;

  Serial.print("Initial pitch: ");
  Serial.println(initialPitch);

  Serial.println();
  Serial.println("System ready.");

  lastIMUTime = micros();
  lastServoTime = millis();
}

void loop()
{
  updatePitch();

  updateServoTarget();
  updateServo();

  if (DEBUG_SERIAL &&
      millis() - lastPrintTime > 100)
  {
    lastPrintTime = millis();

    float encoderAngle =
      readAS5600Degrees();

    float actualServoAngle =
      encoderToServoAngle(encoderAngle);

    Serial.print("Pitch: ");
    Serial.print(pitch, 2);

    Serial.print(" | Pitch change: ");
    Serial.print(pitch - initialPitch, 2);

    Serial.print(" | Target: ");
    Serial.print(targetServoAngle, 2);

    Serial.print(" | Encoder: ");
    Serial.print(encoderAngle, 2);

    Serial.print(" | Servo: ");
    Serial.println(actualServoAngle, 2);
  }
}