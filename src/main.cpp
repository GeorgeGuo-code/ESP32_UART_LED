#include <Arduino.h>

#define LED_PIN_1 4
#define LED_PIN_2 18
#define LED_PIN_3 19
#define LED_PIN_4 21
#define LED_PIN_5 22
#define LED_PIN_6 23



void setup() {
    pinMode(LED_PIN_1, OUTPUT);
    pinMode(LED_PIN_2, OUTPUT);
    pinMode(LED_PIN_3, OUTPUT);
    pinMode(LED_PIN_4, OUTPUT);
    pinMode(LED_PIN_5, OUTPUT);
    pinMode(LED_PIN_6, OUTPUT);
    
    Serial.begin(115200);
    Serial.println("串口已就绪");
    Serial.println("输入 ‘1’ - ‘6’ 点亮对应LED，再次输入 ‘1’ - ‘6’ 熄灭对应LED");
}

void loop() {
    // LED signals
    static bool ledIsOn[6] = {false, false, false, false, false, false};
    
    static int LED[6] = {LED_PIN_1, LED_PIN_2, LED_PIN_3, LED_PIN_4, LED_PIN_5, LED_PIN_6};

    if (Serial.available() > 0) {
        char cmd = Serial.read();
        if (cmd >= '1' && cmd <= '6') {
            int ledIndex = cmd - '1';
            ledIsOn[ledIndex] = !ledIsOn[ledIndex]; // Toggle LED state
            digitalWrite(LED[ledIndex], ledIsOn[ledIndex] ? HIGH : LOW);
            Serial.printf("LED %d %s\n", ledIndex + 1, ledIsOn[ledIndex] ? "点亮" : "熄灭");
        } else {
            Serial.println("无效输入，请输入 ‘1’ - ‘6’");
        }
    }
}