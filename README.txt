M5 TOUGHC5 - SQUARELINE HELLO WORLD

Tap the HELLO button. lblMessage will display HELLO WORLD!
The label starts empty. A click is completed when you release the button.

ARDUINO SETUP
Board package: M5Stack 3.3.10 (already installed).
Board: Tools > Board > M5Stack > M5ToughC5.
Libraries: M5Unified 0.3.1, M5GFX 0.3.1, lvgl 8.3.11.
Tools settings:
  Flash Size: 16MB (128Mb)
  Partition Scheme: 16M Flash (3MB APP/9.9MB FATFS)
  PSRAM: Enabled
  USB CDC On Boot: Enabled
  CPU Frequency: 240MHz
Select your device's USB port, click Verify, then Upload.
Serial Monitor: 115200 baud.

LVGL CONFIGURATION
The existing Documents/Arduino/libraries/lv_conf.h already has:
  LV_COLOR_DEPTH 16
  LV_COLOR_16_SWAP 0
  LV_TICK_CUSTOM 1, with millis() as the time source
The sketch supports either the custom tick or manual ticks, without counting
time twice. Do not upgrade LVGL to version 9 for this SquareLine export.

SQUARELINE WORKFLOW
Keep the project at 320 x 240, 16-bit color, LVGL 8.3.11.
Continue exporting UI files into this sketch's ui folder.
Keep the btnHello and lblMessage names (C names ui_btnHello/ui_lblMessage).
The click callback is registered in the .ino after ui_init(); SquareLine
does not need an event action for this example.
The ui_sources.c adapter compiles all six currently exported C files.
If you add screens, fonts, images or a ui_events.c in future, add their
#include lines to ui_sources.c too. Do not also copy the UI to src/.
The HELLO caption is currently a separate ui_Label1 over the button.
The sketch clears its clickable flag. If you remove/rename that label,
remove/update the matching lv_obj_clear_flag line in setup().

HARDWARE
M5Unified/M5GFX initialize the ILI9342C display, CHSC6540 touch controller
(I2C address 0x2E, SDA GPIO2, SCL GPIO3), M5PM1 and M5IOE1 power/reset
controls. No separate touch library or TFT_eSPI setup is needed.
M5GFX 0.3.x uses rotation 0 for native landscape on this board.

LIBRARY UPDATE NOTE
The installed M5Unified 0.2.11 and M5GFX 0.2.17 predate ToughC5 support.
The required update affects other sketches using those shared libraries.
M5GFX 0.3.x changed rotation numbering for some boards; older sketches
using setRotation(1) for native landscape may need setRotation(0).

REFERENCES
https://docs.m5stack.com/en/arduino/toughc5/program
https://docs.m5stack.com/en/arduino/toughc5/touch
https://github.com/m5stack/M5Unified/releases/tag/0.3.1
https://github.com/m5stack/M5GFX/releases/tag/0.3.1
