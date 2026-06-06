/**
 * ESP32 + 128x64 I2C OLED 播放 Rick Astley 动画
 * 适配 PlatformIO + Adafruit_SSD1306 库
 *
 * 硬件接线 (默认 I2C):
 *   OLED SDA -> GPIO 21
 *   OLED SCL -> GPIO 22
 *   OLED VCC -> 3.3V
 *   OLED GND -> GND
 *
 * 如果用了别的引脚,在 setup() 里改 Wire.begin(SDA, SCL);
 */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "oled_animation.h"

// ============= 配置 =============
#define SCREEN_W  128
#define SCREEN_H  64
#define OLED_ADDR 0x3C          // 大多数模块 0x3C
#define OLED_RESET -1           // 复位引脚,-1 表示共享 Arduino 复位

// I2C 引脚(ESP32 默认)
#define I2C_SDA 21
#define I2C_SCL 22
// ===============================

Adafruit_SSD1306 display(SCREEN_W, SCREEN_H, &Wire, OLED_RESET);

// 帧缓冲(ESP32 有充足 PSRAM,直接放 1024 字节毫无压力)
static uint8_t frameBuf[ANIM_FRAME_SIZE];

// 播放控制
static uint32_t frameIdx = 0;
static uint32_t lastFrameMs = 0;

void drawFrame(uint32_t idx) {
  // 从 flash (const) 直接 memcpy 到 RAM
  // ESP32 上 PROGMEM 是 no-op,const 数据本来就在 flash,memcpy 一次即可
  memcpy(frameBuf, anim_frames[idx], ANIM_FRAME_SIZE);

  display.clearDisplay();
  display.drawBitmap(0, 0, frameBuf, ANIM_FRAME_W, ANIM_FRAME_H, SSD1306_WHITE);
  display.display();
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println(F("\n[OLED Rickroll] 启动..."));

  // 初始化 I2C(ESP32 默认 SDA=21, SCL=22)
  Wire.begin(I2C_SDA, I2C_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println(F("SSD1306 初始化失败,请检查接线"));
    while (true) { delay(1000); }
  }

  display.clearDisplay();
  display.display();

  Serial.printf("动画数据大小: %lu KB\n", (unsigned long)(ANIM_FRAMES * ANIM_FRAME_SIZE) / 1024);
  Serial.printf("帧率: %d FPS, 间隔: %d ms\n", ANIM_FPS, ANIM_INTERVAL_MS);
  Serial.println(F("开始播放..."));
}

void loop() {
  uint32_t now = millis();

  if (now - lastFrameMs >= ANIM_INTERVAL_MS) {
    lastFrameMs = now;
    drawFrame(frameIdx);
    frameIdx = (frameIdx + 1) % ANIM_FRAMES;  // 循环播放
  }

  // ESP32 上 loop 里还能干别的:读传感器、监听串口等
  // 比如通过串口命令控制:
  //   'r' 重新从头播放
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'r') {
      frameIdx = 0;
      Serial.println(F("重新播放"));
    }
  }
}
