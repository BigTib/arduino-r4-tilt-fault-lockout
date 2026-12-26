# arduino-r4-tilt-fault-lockout
**Description**
Tilt-triggered fail-safe lockout and RTC fault logger on Arduino UNO R4 WiFi using finite state machine logic, non-blocking millis() debouncing, and a servo actuator.

**Image of Arduino and Breadboard in Locked Out State:**
<img width="2485" height="2994" alt="IMG_3903" src="https://github.com/user-attachments/assets/73b8dd53-6d35-43b2-86ea-e5af2ebe9996" />

**GIF of System in action:**
<img width="226" height="402" alt="AdobeExpress-IMG_39051-ezgifcom-optimize" src="https://github.com/user-attachments/assets/6b4cc966-8310-4bc9-908e-bc9e6801f1b4?raw=true" />

**System Block Diagram:**
<img width="122" height="872" alt="image" src="https://github.com/user-attachments/assets/f9b7687f-4dd1-427c-bc72-133666633390" />

**Schematic (TinkerCAD only has R3 board however R4 was used in project):**
<img width="2200" height="1700" alt="Tilt Fault Logger" src="https://github.com/user-attachments/assets/1e3a74eb-ab23-4329-824f-0aacc089a784" />


**FIRMWARE ARCHITECTURE:**
Armed (When tilt sensor is upright): Servo at 0 degrees, LED Matrix displays check mark.
Tilt Fault (When tilt sensor is not upright): Servo at 180 degrees, LED Matrix displays exclamation mark, internal fault counter increases by one, uses millis() debouncing to filter out small disconnects (like flicks and quick movements).
Locked Out (Occurs on third tilt fault): Servo at 180 degrees, LED Matrix displays an X, state cannot change even if tilt sensor returns to upright position.

**Sample RTC LOGS**
Fault Logged at: 2026-12-26T10:50:16
Fault Logged at: 2026-12-26T10:50:19
Fault Logged at: 2026-12-26T10:50:26
Lock Out Logged at: 2026-12-26T10:50:26

**Breaks and Fixes**
Originally the servo motor would move whenever the tilt sensor experienced a flick or any fast movement because of the sensor's internal metal ball disconnecting for fractions of seconds. This would lead to the servo motor freaking out and ending half locked as it bounced between the Armed and Tilt Fault states. The fix to this came with a debounce filter using the millis() function to track whether or not the disconnect has been active for over 300 ms. If it has it is treated like a fault and the Tilt Fault state is triggered, if not the Arduino stays in the Armed state.
