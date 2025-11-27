#include <Arduino.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <SPI.h>
#include <lvgl.h>
#include "ui.h"

#define TFT_BL 21

static const uint16_t screenWidth = 320;
static const uint16_t screenHeight = 240;

static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf[screenWidth * 10];

TFT_eSPI tft = TFT_eSPI(screenWidth, screenHeight);

#define XPT2046_IRQ  36
#define XPT2046_MOSI 32
#define XPT2046_MISO 39
#define XPT2046_CLK  25
#define XPT2046_CS   33

SPIClass tsSpi = SPIClass(VSPI);
XPT2046_Touchscreen ts(XPT2046_CS, XPT2046_IRQ);

uint16_t touchMinX = 200, touchMaxX = 3700;
uint16_t touchMinY = 240, touchMaxY = 3800;

// Timer để chuyển màn hình
static lv_timer_t *screen_timer = NULL;

void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);
    tft.startWrite();
    tft. setAddrWindow(area->x1, area->y1, w, h);
    tft.pushColors((uint16_t *)&color_p->full, w * h, true);
    tft. endWrite();
    lv_disp_flush_ready(disp);
}

void my_touchpad_read(lv_indev_drv_t *indev_drv, lv_indev_data_t *data) {
    if (ts. touched()) {
        TS_Point p = ts.getPoint();
        data->point.x = map(p.x, touchMinX, touchMaxX, 0, screenWidth - 1);
        data->point.y = map(p.y, touchMinY, touchMaxY, 0, screenHeight - 1);
        data->state = LV_INDEV_STATE_PR;
    } else {
        data->state = LV_INDEV_STATE_REL;
    }
}

// Callback chuyển màn hình
void switch_to_screen2(lv_timer_t *timer) {
    // Chuyển sang Screen2 với animation
    _ui_screen_change(&ui_Screen2, LV_SCR_LOAD_ANIM_FADE_ON, 500, 0, &ui_Screen2_screen_init);
    
    // Xóa timer sau khi chuyển
    lv_timer_del(timer);
    screen_timer = NULL;
    
    Serial.println("Switched to Screen2");
}

void setup() {
    Serial. begin(115200);
    
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);
    
    tft. begin();
    tft.setRotation(3);
    tft.fillScreen(TFT_BLACK);
    
    tsSpi. begin(XPT2046_CLK, XPT2046_MISO, XPT2046_MOSI, XPT2046_CS);
    ts.begin(tsSpi);
    ts.setRotation(3);
    
    lv_init();
    lv_disp_draw_buf_init(&draw_buf, buf, NULL, screenWidth * 10);
    
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv. hor_res = screenWidth;
    disp_drv. ver_res = screenHeight;
    disp_drv. flush_cb = my_disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);
    
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv. type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = my_touchpad_read;
    lv_indev_drv_register(&indev_drv);
    
    // Khởi tạo UI
    ui_init();
    
    // Tạo timer chuyển màn hình sau 3 giây (3000ms)
    screen_timer = lv_timer_create(switch_to_screen2, 2000, NULL);
    
    Serial.println("Setup done!  Will switch to Screen2 in 2 seconds.. .");
}

void loop() {
    lv_timer_handler();
    delay(5);
}