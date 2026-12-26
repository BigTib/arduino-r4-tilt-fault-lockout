#include "Arduino_LED_Matrix.h"

ArduinoLEDMatrix matrix;

void setup() {
  // put your setup code here, to run once:
  matrix.begin();
}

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

void loop() {
  // put your main code here, to run repeatedly:
  matrix.loadFrame(CheckMark);
  delay(1000);
  matrix.loadFrame(ExclamationMark);
  delay(1000);
  matrix.loadFrame(XMark);
  delay(1000);
}
