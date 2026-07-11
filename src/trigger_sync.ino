const int pwminput = 12;
const int pwmoutput = 4;

volatile unsigned long pulseStartTime;
hw_timer_t *timer = NULL;
portMUX_TYPE timerMux = portMUX_INITIALIZER_UNLOCKED;

void IRAM_ATTR handle() {
  unsigned long currentTime = micros();
  pulseStartTime = currentTime;
  
  if (timer != NULL) {
    timerAlarmDisable(timer); // 타이머 일시 정지
    timerWrite(timer, 0);     // 타이머 리셋
    timerAlarmEnable(timer);  // 타이머 재시작
  }
}

void IRAM_ATTR onTimer() {
  static bool state = false;
  state = !state;
  digitalWrite(pwmoutput, state ? HIGH : LOW);
}


 void setup() {
    Serial.begin(115200); // USB 시리얼 포트 설정
    Serial1.begin(9600, SERIAL_8N1, 18, 19); 
    Serial2.begin(460800, SERIAL_8N1, 16, 17); // GPS 수신용 시리얼 포트 설정 (TX: GPIO 17, RX: GPIO 16)
    Serial.println("ESP32 Serial Test Start");
    pinMode(pwminput, INPUT);
    pinMode(pwmoutput, OUTPUT);
    attachInterrupt(digitalPinToInterrupt(pwminput), handle, RISING);
    timer = timerBegin(0, 80, true); // 80 분주 (1MHz 타이머 주기)
    timerAttachInterrupt(timer, &onTimer, true);
    timerAlarmWrite(timer, (1000000 / 30) / 2, true); // 30Hz 주기 50% 듀티 사이클 (마이크로초 단위)
    timerAlarmEnable(timer); // 타이머 알람 활성화
}

void loop() {
    // Serial2에서 GPS 데이터 수신 확인
    if (Serial2.available()) {
        while (Serial2.available()) {
            char c = Serial2.read();
            Serial.write(c);// USB 시리얼로 데이터 출력
            Serial1.write(c);  // GPS 데이터를 Serial1으로 출력
        }
    }

    /* Serial1에서 출력된 데이터 확인
    if (Serial1.available()) {
        while (Serial1.available()) {
          char c = Serial1.read();
          Serial.write(c);
        }
    }
    */

}