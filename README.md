# ESP Projects

A collection of standalone Arduino sketches for ESP32 and ESP8266 boards. Each project has its own folder; this is not a single firmware build.

## Getting started

1. Install the Arduino IDE and the board support package for your ESP32 or ESP8266.
2. Open the `.ino` file inside the project folder and select your specific board. In the XIAO INA226 project, open one example folder at a time.
3. Install any libraries listed in the sketch's `#include` lines. Review the sketch's pin assignments and adjust them for your hardware before uploading.
4. For networked projects, replace the Wi-Fi, email, or endpoint placeholders locally. Do not commit real credentials or put example controls on the public internet.

These are snapshots from independent projects. Library compatibility, compiling against current board packages, and operation on hardware have not been verified for the collection. Existing attribution and project-specific license notices are retained; the collection does not supply a blanket license.

## ESP32

- [Control IFTTT With ESP32](ESP32/Control_IFTTT_With_ESP32/)
- [Control LED Or Relay](ESP32/ESP32-Control_LED_Or_Relay/)
- [Control Servo With Potentiometer](ESP32/ESP32-Control_Servo_With_Potentiometer/)
- [Control Servo With Serial Monitor](ESP32/ESP32-Control_Servo_With_Serial_Monitor/)
- [DHT11 Temp Sensor](ESP32/ESP32-DHT11_Temp_Sensor/)
- [Drone LED PCB Color Wipe On](ESP32/ESP32-Drone_LED_PCB-Color_Wipe_On/)
- [Drone LED PCB Color Wipe On Off](ESP32/ESP32-Drone_LED_PCB-Color_Wipe_On_Off/)
- [Drone LED PCB Main](ESP32/ESP32-Drone_LED_PCB_Main/)
- [INA226 Send Voltage To NodeRed](ESP32/ESP32-INA226_Send_Voltage_To_NodeRed/)
- [RC Controller BTS7960 Auto Center Steering](ESP32/ESP32-RC_Controller_BTS7960_Auto_Center_Steering/)
- [RC Controller Signal Display](ESP32/ESP32-RC_Controller_Signal_Display/)
- [RC Controller to BTS7960 Driver](ESP32/ESP32-RC_Controller_to_BTS7960_Driver/)
- [RC Controller to Dual Relay](ESP32/ESP32-RC_Controller_to_Dual_Relay/)
- [RC Controller to Relay](ESP32/ESP32-RC_Controller_to_Relay/)
- [Read Battery Voltage](ESP32/ESP32-Read_Battery_Voltage/)
- [Read INA226](ESP32/ESP32-Read_INA226/)
- [Read INA226 Voltage](ESP32/ESP32-Read_INA226_Voltage/)
- [Send Pin Status To NodeRed](ESP32/ESP32-Send_Pin_Status_To_NodeRed/)
- [Send Voltage DHT11 To NodeRed](ESP32/ESP32-Send_Voltage_DHT11_To_NodeRed/)
- [Send Voltage To NodeRed](ESP32/ESP32-Send_Voltage_To_NodeRed/)
- [Send Web Request Touching Pin To GND](ESP32/ESP32-Send_Web_Request_Touching_Pin_To_GND/)
- [View Angle AS5600](ESP32/ESP32-View_Angle_AS5600/)
- [Blinds](ESP32/Blinds/)
- [Blinds Old](ESP32/Blinds_Old/)
- [Drone Servo](ESP32/Drone_Servo/)
- [Trigger Camera](ESP32/Trigger_Camera/)
- [XIAO INA226 Battery Monitor Examples](ESP32/XIAO-INA226-Battery-Monitor-Examples/)

- [Back Bike Light](ESP32/Back_Bike_Light/)
- [Drone PCB Main 2](ESP32/Drone_PCB_Main_2/)

## ESP8266

- [Control IFTTT With ESP8266](ESP8266/Control_IFTTT_With_ESP8266/)
- [Email When Booted](ESP8266/ESP8266-Email-When-Booted/)
- [Email When GPIO Touched](ESP8266/ESP8266-Email-When-GPIO-Touched/)
- [Email When GPIO Touched Not Touched](ESP8266/ESP8266-Email-When-GPIO-Touched-Not-Touched/)
- [ESP8266 LED Webinterface](ESP8266/ESP8266_LED_Webinterface/)

## Prototypes

- [Vehicle-control prototype notes](Prototypes/) (documentation only).

## Related tutorial

- [ESP32 Servo Motor Web Server](https://randomnerdtutorials.com/esp32-servo-motor-web-server-arduino-ide/) (upstream tutorial; its sketch is not copied here).
