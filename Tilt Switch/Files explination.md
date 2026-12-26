**These are the 3 arduino files I used to program the R4 Board for this project**

**Tilt_Switch_LED:**
Used to learn how the tilt switch works, how to wire it, and exposed me to the issue of having quick disconnects. Used a new component with one that is familiar in order to help learn and become comfterable with the tilt switch.
Some of the code in this file made it over to the final file, as the logic for checking if the switch was on of off was already there.

**Tilt_Switch_Matrix_Frames**
Used to learn how the Arduino R4's LED Matrix works, draw the frames needed for the program, and display them. The frames drawn in this file are copy and pasted into the final file as they were drawn here to avoid clutter in the main file.

**Tilt_Switch_Lock**
Final file and code used for this project, incorporating both previous files and introducing the servo motor, debounce filter, and RTC logging.
