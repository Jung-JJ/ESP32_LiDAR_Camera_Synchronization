# ESP32 기반 LiDAR–Camera Hardware Synchronization

## 프로젝트 소개

2학년 1학기 자율주행 동아리에서 진행한 센서 융합 프로젝트이다.

Point Cloud를 생성하는 과정에서 LiDAR와 Basler Camera의 데이터 취득 시점이 일치하지 않아 센서 간 시간 동기화(Hardware Synchronization)가 필요하였다.

팀에서 설계한 센서 동기화 시스템에서 나는 ESP32를 이용한 Trigger 생성 모듈의 구현과 검증을 담당하였다.

GPS의 Time Pulse(TP)를 기준 신호(Reference Signal)로 사용하여 ESP32에서 30Hz Trigger를 생성하고 Camera Trigger 입력으로 전달하는 기능을 구현하였다.

---

# 시스템 구성

<p align="center">
<img src="images/system.jpg" width="700">
</p>

> 프로젝트에서 사용한 전체 시스템

```text
GPS (1Hz Time Pulse)
        │
        ▼
     ESP32
 ┌─────────────────┐
 │ GPIO Interrupt  │
 │ Hardware Timer  │
 │ UART            │
 └─────────────────┘
        │
   30Hz Trigger
        │
     NOT Gate
        │
        ▼
Basler Camera Trigger

Camera ───── Ethernet ─────► PC

LiDAR ───── Ethernet ─────► PC
```

---

# 개발 환경

| Item | Description |
|------|-------------|
| MCU | ESP32-WROOM-32 |
| IDE | Arduino IDE |
| GPS | u-blox C099-F9P |
| Camera | Basler a2A1920-51gcBAS |
| LiDAR | Velodyne VLP-16 |
| OS | Ubuntu 20.04 |

---

# 담당 역할

- ESP32 Firmware 개발
- Hardware Timer를 이용한 30Hz Trigger 생성
- GPIO Interrupt를 이용한 기준 신호 동기화
- UART 기반 GPS 데이터 전달 구조 구현
- 팀에서 제공한 회로도를 기반으로 Trigger Board 제작
- NOT Gate를 이용한 Trigger 신호 반전
- 오실로스코프를 이용한 Trigger 신호 검증

---

# 구현 내용

GPS 모듈에서 출력되는 1Hz Time Pulse(TP)를 ESP32 GPIO 인터럽트 입력으로 사용하였다.

외부 기준 신호가 입력되면 Hardware Timer를 초기화하여 Trigger 신호의 기준 시점을 GPS 시간에 맞추도록 구현하였다.

Hardware Timer를 이용하여 30Hz Trigger를 생성하고 이를 Camera Trigger 입력으로 출력하였다.

또한 UART를 이용하여 GPS 데이터를 다른 장치로 전달하는 구조도 함께 구현하였다.

Camera와 LiDAR의 Trigger 입력 논리가 서로 달랐기 때문에 NOT Gate를 이용하여 Trigger 신호를 반전시켜 Camera 입력 조건에 맞도록 회로를 구성하였다.

프로젝트에서 사용한 소스코드는 `src/trigger_sync.ino`에서 확인할 수 있다.

---

# ESP32 Trigger Board

<p align="center">
<img src="images/circuit.jpg" width="600">
</p>

브레드보드에서 동작을 검증한 후 팀에서 제공한 회로도를 기반으로 범용 PCB에 직접 납땜하여 Trigger Board를 제작하였다.

---

# Prototype

<p align="center">
<img src="images/prototype.jpg" width="600">
</p>

u-blox C099-F9P GPS와 ESP32를 브레드보드 환경에서 연결하여 Time Pulse(TP) 신호와 UART 통신을 확인하였다.

GPS의 TP(Time Pulse)를 ESP32의 GPIO 입력으로 연결하여 Trigger 생성 기준 신호로 사용하였으며, UART를 이용한 GPS 데이터 전달 기능도 함께 구현하였다.
---

# Signal Verification

<p align="center">
<img src="images/oscilloscope.jpg" width="700">
</p>

GPS Time Pulse와 ESP32에서 생성한 30Hz Trigger 신호를 오실로스코프로 측정하여 기준 신호에 맞추어 Trigger가 정상적으로 생성되는 것을 확인하였다.

또한 생성한 Trigger를 이용하여 LiDAR와 Basler Camera가 정상적으로 동기화되는 것을 확인하였다.

---

# 개발 과정에서 발생한 이슈

프로젝트 진행 중 GPS Time Pulse와 UART 기반 GPS 데이터 전달을 동시에 사용하는 과정에서 문제가 발생하였다.

문제는 팀장(선배)이 먼저 발견하였고, 나는 인터넷 자료와 u-blox 데이터시트, User Guide를 찾아보며 원인을 함께 분석하였다.

이 프로젝트를 계기로 처음으로 데이터시트를 읽고 필요한 정보를 찾아보는 경험을 하였으며, 하드웨어 인터페이스를 문서를 통해 확인하는 방법을 배울 수 있었다.

프로젝트 기간 내 해당 문제는 해결하지 못하여 GPS 기반 데이터 전달 기능은 최종 시스템에 적용하지 않았고, 이후 팀에서는 LiDAR와 Camera를 직접 동기화하는 방향으로 프로젝트를 진행하였다.

나는 ESP32 기반 Trigger 생성과 신호 검증을 담당하여 프로젝트를 마무리하였다.

---

# 프로젝트 결과

- ESP32 Hardware Timer를 이용한 30Hz Trigger 생성
- GPIO Interrupt를 이용한 기준 신호 동기화
- NOT Gate를 이용한 Camera Trigger 신호 반전
- 오실로스코프를 이용한 Trigger 신호 검증
- LiDAR와 Basler Camera의 Hardware Synchronization 확인

---

# 프로젝트를 통해 배운 점

이 프로젝트는 대학교 2학년 1학기에 참여한 첫 번째 자율주행 프로젝트였다.

당시에는 임베디드 시스템 개발 경험이 많지 않았지만, ESP32 펌웨어를 구현하고 Hardware Timer와 GPIO Interrupt를 실제 시스템에 적용하는 경험을 할 수 있었다.

또한 수업에서 이론으로만 배웠던 오실로스코프를 직접 사용하여 신호를 측정하고 검증하였고, 팀에서 제공한 회로도를 기반으로 범용 PCB에 납땜하여 하드웨어를 제작하는 과정도 경험하였다.

프로젝트 진행 중 문제가 발생했을 때 인터넷 자료와 데이터시트를 찾아보며 원인을 분석하는 과정을 처음 경험하였고, 이후 임베디드 프로젝트를 수행할 때 데이터시트를 참고하는 습관을 갖게 되었다.

비록 GPS 기반 데이터 전달 기능은 최종 시스템에 적용하지 못했지만, ESP32를 이용한 Trigger 생성과 LiDAR–Camera 동기화는 정상적으로 구현 및 검증할 수 있었으며, 하드웨어와 소프트웨어가 함께 동작하는 임베디드 시스템 개발 과정을 처음 경험한 프로젝트로 남아 있다.

---

# 기술 스택

`ESP32` `Arduino IDE` `Hardware Timer` `GPIO Interrupt` `UART` `Oscilloscope` `Digital Logic` `Basler Camera` `Velodyne VLP-16`