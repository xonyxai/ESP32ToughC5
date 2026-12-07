// M5Stack ToughC5 + SquareLine Studio (LVGL 8.3.11).
// Board: M5ToughC5. Libraries: M5Unified 0.3.1, M5GFX 0.3.1, lvgl 8.3.11.
#include <M5Unified.h>
#include <lvgl.h>
#include "ui/ui.h"

#if !defined(CONFIG_IDF_TARGET_ESP32C5)
#error "Select the M5ToughC5 board in Tools > Board."
#endif
#if LVGL_VERSION_MAJOR != 8 || LVGL_VERSION_MINOR != 3
#error "This SquareLine export requires LVGL 8.3.x (tested with 8.3.11)."
#endif
#if LV_COLOR_DEPTH != 16 || LV_COLOR_16_SWAP != 0
#error "Set LV_COLOR_DEPTH to 16 and LV_COLOR_16_SWAP to 0 in lv_conf.h."
#endif

static constexpr uint16_t SCREEN_WIDTH = 320;
static constexpr uint16_t SCREEN_HEIGHT = 240;
static constexpr uint16_t BUFFER_ROWS = 20;

// A small partial-frame buffer keeps RAM use low (12,800 bytes).
static lv_color_t pixels[SCREEN_WIDTH * BUFFER_ROWS];
static lv_disp_draw_buf_t drawBuffer;
static lv_disp_drv_t displayDriver;
static lv_indev_drv_t touchDriver;

int GREEN_PIN = 23;
int YELLOW_PIN = 24;
int RED_PIN = 6;

// OPTO 22 Reverse Logic
#define OFF HIGH
#define ON  LOW

bool GreenLightStatus;
bool YellowLightStatus;
bool RedLightStatus;


static void flushDisplay(lv_disp_drv_t *driver, const lv_area_t *area,
                         lv_color_t *colors) {
  const uint32_t width = area->x2 - area->x1 + 1;
  const uint32_t height = area->y2 - area->y1 + 1;

  // pushImage is synchronous. M5GFX swaps the unswapped LVGL RGB565 pixels.
  M5.Display.startWrite();
  M5.Display.pushImage(area->x1, area->y1, width, height,
                       reinterpret_cast<const uint16_t *>(colors));
  M5.Display.endWrite();
  lv_disp_flush_ready(driver);
}

static void readTouch(lv_indev_drv_t *driver, lv_indev_data_t *data) {
  (void)driver;
  static lv_point_t lastPoint = {0, 0};
  data->state = LV_INDEV_STATE_REL;

  // M5.update() refreshes the built-in CHSC6540 through M5Unified/M5GFX.
  if (M5.Touch.getCount() > 0) {
    const auto &touch = M5.Touch.getDetail();
    if (touch.isPressed() && touch.x >= 0 && touch.x < SCREEN_WIDTH &&
        touch.y >= 0 && touch.y < SCREEN_HEIGHT) {
      lastPoint.x = touch.x;
      lastPoint.y = touch.y;
      data->state = LV_INDEV_STATE_PR;
    }
  }
  data->point = lastPoint;
}


static void handleGreenSwitchClick(lv_event_t *e)
{
    GreenLightStatus = lv_obj_has_state(ui_swGreen, LV_STATE_CHECKED);
    digitalWrite(GREEN_PIN, GreenLightStatus ? ON: OFF);
    Serial.print("Green Switch Status is ");
    Serial.println(GreenLightStatus ? "ON" : "OFF");
}

static void handleYellowSwitchClick(lv_event_t *e)
{
    YellowLightStatus = lv_obj_has_state(ui_swYellow, LV_STATE_CHECKED);
    digitalWrite(YELLOW_PIN, YellowLightStatus ? ON: OFF);
    Serial.print("Yellow Switch Status is ");
    Serial.println(YellowLightStatus ? "ON" : "OFF");
}

static void handleRedSwitchClick(lv_event_t *e)
{
    RedLightStatus = lv_obj_has_state(ui_swRed, LV_STATE_CHECKED);
    digitalWrite(RED_PIN, RedLightStatus ? ON: OFF);
    Serial.print("Red Switch Status is ");
    Serial.println(RedLightStatus ? "ON" : "OFF");
}


void setup() {
  auto config = M5.config();
  config.serial_baudrate = 115200;
  config.internal_imu = false;
  config.internal_mic = false;
  config.internal_spk = false;
  config.external_display_value = 0;
  M5.begin(config);

  // M5GFX 0.3.x uses rotation 0 for the native 320 x 240 landscape view.
  M5.Display.setRotation(0);
  M5.Display.setColorDepth(16);
  M5.Display.setSwapBytes(true);
  M5.Display.setBrightness(180);
  M5.Display.fillScreen(TFT_BLACK);

  if (M5.getBoard() != m5::board_t::board_M5ToughC5 ||
      M5.Display.width() != SCREEN_WIDTH ||
      M5.Display.height() != SCREEN_HEIGHT) {
    Serial.println("ToughC5 display initialization failed. Check M5 library versions.");
    while (true) { delay(1000); }
  }
  if (!M5.Touch.isEnabled()) {
    Serial.println("Warning: CHSC6540 touch initialization failed.");
  }

  pinMode(GREEN_PIN, OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
  pinMode(RED_PIN, OUTPUT);

  digitalWrite(GREEN_PIN, OFF);
  digitalWrite(YELLOW_PIN, OFF);
  digitalWrite(RED_PIN, OFF);


  lv_init();
  lv_disp_draw_buf_init(&drawBuffer, pixels, nullptr,
                        SCREEN_WIDTH * BUFFER_ROWS);
  lv_disp_drv_init(&displayDriver);
  displayDriver.hor_res = SCREEN_WIDTH;
  displayDriver.ver_res = SCREEN_HEIGHT;
  displayDriver.flush_cb = flushDisplay;
  displayDriver.draw_buf = &drawBuffer;
  lv_disp_drv_register(&displayDriver);

  lv_indev_drv_init(&touchDriver);
  touchDriver.type = LV_INDEV_TYPE_POINTER;
  touchDriver.read_cb = readTouch;
  lv_indev_drv_register(&touchDriver);

  ui_init();
  
  Serial.println("Ready!");

  lv_obj_add_event_cb(ui_swGreen, handleGreenSwitchClick, LV_EVENT_VALUE_CHANGED, nullptr);
  lv_obj_add_event_cb(ui_swYellow, handleYellowSwitchClick, LV_EVENT_VALUE_CHANGED, nullptr);
  lv_obj_add_event_cb(ui_swRed, handleRedSwitchClick, LV_EVENT_VALUE_CHANGED, nullptr);
}

void loop() {
  M5.update();

  // Your existing lv_conf.h uses millis() directly (LV_TICK_CUSTOM = 1).
  // Only increment manually when a different config disables the custom tick.
#if !LV_TICK_CUSTOM
  static uint32_t lastTick = millis();
  const uint32_t now = millis();
  lv_tick_inc(now - lastTick);
  lastTick = now;
#endif

  lv_timer_handler();
  delay(5);
}
