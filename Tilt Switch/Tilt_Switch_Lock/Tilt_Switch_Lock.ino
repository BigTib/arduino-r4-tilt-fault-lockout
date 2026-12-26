#include <Servo.h>
#include "Arduino_LED_Matrix.h"
#include "RTC.h"
//Initialize Servo and Matrix
  ArduinoLEDMatrix matrix;
  Servo lockServo;

//Intitialize Variables
  unsigned long faultTime = 0;
  bool isConnected = true;
  bool faultTriggered = false;
  const int buttonPin = 7;
  const int servoPin = 2;
  int faultCount = 0;
  // 0 = armed, 1 = fault, 2 = locked
  static int stateNum = 0;

//Function Declarations
  void state_armed();
  void state_fault();
  void state_lockedOut();
  int faultFilter(long oldTime, long newTime);

//Matrix Frames
  const uint32_t CheckMark[] = {
	
    0x600e01,
    0xc6387783,
    0xf01e00c0,
    66
    };
  const uint32_t ExclamationMark[] = {

	  0xf00f00f,
	  0xf00f00,
	  0x60000060,
	  66	
    };

  const uint32_t XMark[] = {

    0x70e79e3f,
    0xc0f00f03,
    0xfc79e70e,
    66
    
    };



void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  matrix.begin();
  lockServo.attach(servoPin);
  
  //RTC & Serial Setup
    Serial.begin(9600);
    while (!Serial); // Wait for Serial Monitor to open

    RTC.begin();

    // Set initial time: Day, Month, Year, Hour, Minute, Second, DayOfWeek, DST
    RTCTime startTime(26, Month::DECEMBER, 2026, 10, 50, 0, DayOfWeek::SATURDAY, SaveLight::SAVING_TIME_INACTIVE);
    RTC.setTime(startTime);
}
//Create Global Time Object
RTCTime currentTime;


void loop() {

if (stateNum != 2){
  RTC.getTime(currentTime);
  // Checks if tilted (disconnected)
    if (digitalRead(buttonPin) == HIGH){
      if (isConnected == true){
        faultTime = millis();
        isConnected = false;
      }

      if (faultTriggered == false && millis() - faultTime >=  300){
        faultCount ++;
        state_fault();
        faultTriggered = true;
        

        if (faultCount == 3){
          state_lockedOut();
        }
      }
    }
  // Must be straight (connected)
    else{
      state_armed();
      faultTriggered = false;
      isConnected = true;
    }
  }
}

//Function Definitions
  void state_armed(){
    matrix.loadFrame(CheckMark);
    lockServo.write(0);
    stateNum = 0;
  }

  void state_fault(){
    matrix.loadFrame(ExclamationMark);
    lockServo.write(180);
    stateNum = 1;
    Serial.print("Fault Logged at: ");
    Serial.println(String(currentTime));

  }

  void state_lockedOut(){
    matrix.loadFrame(XMark);
    lockServo.write(180);
    stateNum = 2;
    Serial.print("Lock Out Logged at: ");
    Serial.println(String(currentTime));
  }


