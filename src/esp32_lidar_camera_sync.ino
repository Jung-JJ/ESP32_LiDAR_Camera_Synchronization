#define HW_UART_BAUD_RATE 9600
#define HW_UART_TX_PIN 17
#define HW_UART_RX_PIN 16

const int PWM_OUT_PIN = 14;
const int PPS_OUT_PIN = 13;
const int PPS_IN_PIN  = 4;

volatile bool ppsReceived = false;
volatile bool ppsTimeout  = false;

hw_timer_t *ppsPulseTimer = NULL;
hw_timer_t *pwmTimer      = NULL;
hw_timer_t *timeoutTimer  = NULL;

const char testNmea[] =
  "$GPRMC,115304.09,A,3621.1649,N,12718.1453,E,0.0,0.0,090824,0.0,E,A*2C";

//30Hz PWM 생성: 약 16.667ms마다 출력 토글
void IRAM_ATTR onPwmTimer() {
  digitalWrite(PWM_OUT_PIN, !digitalRead(PWM_OUT_PIN));
}

//PPS 출력 펄스를 50ms 후 LOW로 변경
void IRAM_ATTR onPpsPulseTimer() {
  digitalWrite(PPS_OUT_PIN, LOW);
  timerAlarmDisable(ppsPulseTimer);
}

//일정 시간 동안 PPS가 들어오지 않은 경우
void IRAM_ATTR onTimeoutTimer() {
  ppsTimeout = true;
}

//외부 PPS Rising Edge
void IRAM_ATTR onPpsRising() {
  ppsReceived = true;
  ppsTimeout = false;

  //PPS 누락 감시 타이머 재시작
  timerWrite(timeoutTimer, 0);
  timerAlarmEnable(timeoutTimer);

  //30Hz 카메라 트리거를 PPS 에지에 맞춰 재동기화
  digitalWrite(PWM_OUT_PIN, HIGH);
  timerWrite(pwmTimer, 0);
  timerAlarmEnable(pwmTimer);
}

void setup() {
  Serial.begin(115200);
  Serial1.begin(
    HW_UART_BAUD_RATE,
    SERIAL_8N1,
    HW_UART_RX_PIN,
    HW_UART_TX_PIN
  );

  pinMode(PWM_OUT_PIN, OUTPUT);
  pinMode(PPS_OUT_PIN, OUTPUT);
  pinMode(PPS_IN_PIN, INPUT);

  digitalWrite(PWM_OUT_PIN, LOW);
  digitalWrite(PPS_OUT_PIN, LOW);

  attachInterrupt(
    digitalPinToInterrupt(PPS_IN_PIN),
    onPpsRising,
    RISING
  );

  //50ms PPS 출력 펄스용 원샷 타이머
  ppsPulseTimer = timerBegin(0, 80, true);
  timerAttachInterrupt(ppsPulseTimer, &onPpsPulseTimer, true);
  timerAlarmWrite(ppsPulseTimer, 50000, false);
  timerAlarmDisable(ppsPulseTimer);

  //30Hz, 50% Duty 출력용 타이머
  pwmTimer = timerBegin(1, 80, true);
  timerAttachInterrupt(pwmTimer, &onPwmTimer, true);
  timerAlarmWrite(pwmTimer, (1000000 / 30) / 2, true);
  timerAlarmDisable(pwmTimer);

  //PPS 누락 감지: 1.5초 동안 입력이 없으면 동작
  timeoutTimer = timerBegin(2, 80, true);
  timerAttachInterrupt(timeoutTimer, &onTimeoutTimer, true);
  timerAlarmWrite(timeoutTimer, 1500000, false);
  timerAlarmDisable(timeoutTimer);
}

void loop() {
  if (ppsReceived) {
    ppsReceived = false;

    //외부 장치에 50ms 폭 PPS 출력 
    digitalWrite(PPS_OUT_PIN, HIGH);
    timerWrite(ppsPulseTimer, 0);
    timerAlarmEnable(ppsPulseTimer);

    //테스트용 GPS NMEA 문장 송신
    Serial1.println(testNmea);
  }

  if (ppsTimeout) {
    ppsTimeout = false;

    timerAlarmDisable(pwmTimer);
    digitalWrite(PWM_OUT_PIN, LOW);
  }
}
