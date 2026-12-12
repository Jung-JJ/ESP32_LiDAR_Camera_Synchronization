# ESP32 기반 LiDAR–Camera Hardware Synchronization

## 프로젝트 소개

2학년 1학기 자율주행 동아리에서 진행한 센서 융합 프로젝트이다.

LiDAR Point Cloud와 Basler Camera Image를 동일한 시점에 취득하기 위해 센서 간 Hardware Synchronization이 필요하였다.

팀에서 설계한 센서 동기화 시스템에서 나는 ESP32 기반 Trigger 생성 모듈의 구현 및 검증을 담당하였다.

GPS의 Time Pulse(TP)를 기준 신호로 사용하여 ESP32에서 30Hz Trigger를 생성하고, LiDAR와 Basler Camera가 동일한 기준 시점에서 동작하도록 Trigger 신호를 제공하였다.

---

# 시스템 구성

<p align="center">
<img src="images/system.jpg" width="700">
</p>

> 프로젝트에서 사용한 전체 시스템

```text
                  GPS
          (1Hz Time Pulse)
                  │
                  ▼
               ESP32
      ┌─────────────────────┐
      │ GPIO Interrupt      │
      │ Hardware Timer      │
      │ UART                │
      └─────────────────────┘
          │             │
          │             │
          ▼             ▼
 Basler Camera      NOT Gate
    Trigger             │
                         ▼
                  LiDAR Trigger

```

### 동작 흐름

1. GPS의 **1Hz Time Pulse(TP)** 를 ESP32의 GPIO 인터럽트 입력으로 사용
2. ESP32 Hardware Timer를 이용하여 **30Hz Trigger** 생성
3. 생성된 Trigger는 **Basler Camera**에 직접 입력
4. **LiDAR는 Trigger 입력 논리에 맞추기 위해 NOT Gate를 거쳐 입력**
5. Camera와 LiDAR 데이터는 Ethernet을 통해 PC로 전송
6. 동일한 기준 신호를 기반으로 센서 데이터를 취득하여 Hardware Synchronization을 수행

---

# 개발 환경

| Item   | Description            |
| ------ | ---------------------- |
| MCU    | ESP32-WROOM-32         |
| IDE    | Arduino IDE            |
| GPS    | u-blox C099-F9P        |
| Camera | Basler a2A1920-51gcBAS |
| LiDAR  | Velodyne VLP-16        |
| OS     | Ubuntu 20.04           |

---

# 담당 역할

* ESP32 Firmware 개발
* Hardware Timer를 이용한 30Hz Trigger 생성
* GPIO Interrupt를 이용한 기준 신호 동기화
* UART 기반 GPS 데이터 전달 기능 구현 및 테스트
* 팀에서 제공한 회로도를 기반으로 Trigger Board 제작
* LiDAR Trigger 입력을 위한 NOT Gate 회로 적용
* 오실로스코프를 이용한 Trigger 신호 검증

---

# 구현 내용

GPS 모듈에서 출력되는 1Hz Time Pulse(TP) 를 ESP32 GPIO 인터럽트 입력으로 사용하였다.

외부 기준 신호가 입력되면 Hardware Timer를 초기화하여 Trigger 신호의 기준 시점을 GPS 시간에 맞추도록 구현하였다.

Hardware Timer를 이용하여 30Hz Trigger를 생성하고 Basler Camera Trigger 입력으로 직접 출력하였다.

LiDAR는 Camera와 Trigger 입력 논리가 달랐기 때문에 NOT Gate를 이용하여 Trigger 신호를 반전한 후 입력하도록 회로를 구성하였다.

또한 UART 기반 GPS 데이터 전달 기능을 구현하고, 테스트용 NMEA 문장을 이용하여 통신 동작을 검증하였다.

프로젝트에서 사용한 소스코드는 `src/trigger_sync.ino`에서 확인할 수 있다.

---

# ESP32 Trigger Board

<p align="center">
<img src="images/circuit.jpg" width="600">
</p>

브레드보드에서 동작을 확인한 후 팀에서 제공한 회로도를 기반으로 범용 PCB에 직접 납땜하여 Trigger Board를 제작하였다.

---

# GPS Interface

<p align="center">
<img src="images/prototype.jpg" width="600">
</p>

u-blox C099-F9P GPS와 ESP32를 브레드보드 환경에서 연결하여 Time Pulse(TP) 신호와 UART 통신을 확인하였다.

GPS의 TP(Time Pulse)를 ESP32 GPIO 입력으로 연결하여 Trigger 생성의 기준 신호로 사용하였다.

또한 UART 기반 GPS 데이터 전달 기능을 구현하고 테스트하였다.

---

# Trigger Synchronization Test

https://youtube.com/shorts/ZMCQHByKL-s

최종 시스템 적용 전에 ESP32 두 대를 이용하여 Hardware Synchronization 알고리즘을 사전 검증하였다.

- ESP32 #1 : 1Hz 기준 신호 생성
- ESP32 #2 : GPIO Interrupt를 이용하여 기준 신호를 입력받고 Trigger 재동기화 수행

기준 신호가 반복적으로 입력되더라도 Trigger가 동일한 기준 시점에 맞추어 정상적으로 동기화되는 것을 확인하였다.

---

# Signal Verification

<p align="center">
<img src="images/oscilloscope.jpg" width="700">
</p>

GPS Time Pulse(1Hz)와 ESP32에서 생성한 30Hz Trigger 신호를 오실로스코프로 측정하여 기준 신호를 기준으로 Trigger가 정상적으로 생성되는 것을 확인하였다.

생성한 Trigger를 LiDAR와 Basler Camera 입력에 연결하고, GPS Time Pulse와 30 Hz Trigger의 파형 및 기준 시점은 오실로스코프로 확인하였다. 센서 데이터 간 시간 오차는 별도로 측정하지 않았다.

---

# 개발 과정에서 발생한 이슈

프로젝트 진행 중 GPS Time Pulse(PPS)와 UART 기반 GPS 데이터 전달 기능을 함께 사용하는 과정에서 예상과 다른 동작이 발생하였다.

초기에는 인터넷 자료를 중심으로 원인을 찾으려 했지만 해결하지 못하였다. 이후 팀장이 u-blox User Guide와 Datasheet를 기반으로 하드웨어 인터페이스를 분석하여 원인을 확인하였고, 그 과정을 통해 나도 공식 문서를 함께 확인하며 문제를 이해하였다.

이 경험을 계기로 하드웨어 관련 문제는 인터넷 검색에만 의존하기보다 데이터시트와 User Guide를 먼저 확인하는 것이 중요하다는 점을 배우게 되었고, 이후 프로젝트에서는 공식 문서를 함께 참고하며 개발을 진행하였다.

프로젝트 기간 내 GPS 기반 UART 데이터 전달 기능은 최종 시스템에 적용하지 않았으며, 이후 팀에서는 LiDAR와 Camera를 PPS 기준으로 직접 동기화하는 방향으로 시스템을 변경하였다.

나는 ESP32 기반 Trigger 생성, Hardware Timer를 이용한 30 Hz Trigger 생성, 그리고 오실로스코프를 이용한 동기화 검증을 담당하여 프로젝트를 마무리하였다.

---

# 프로젝트 결과

* ESP32 Hardware Timer를 이용한 30Hz Trigger 생성
* GPIO Interrupt를 이용한 기준 신호 동기화
* UART 기반 GPS 데이터 전달 기능 구현 및 테스트
* LiDAR Trigger 입력을 위한 NOT Gate 회로 적용
* 오실로스코프를 이용한 Trigger 신호 검증
* LiDAR·Camera 입력용 Trigger 생성 및 신호 타이밍 확인
* Reset 이후에도 기준 신호를 이용한 Trigger 재동기화 확인

---

# 프로젝트를 통해 배운 점

이 프로젝트는 대학교 2학년 1학기에 참여한 첫 번째 자율주행 프로젝트였다.

당시에는 임베디드 시스템 개발 경험이 많지 않았지만, ESP32 Firmware를 구현하고 Hardware Timer와 GPIO Interrupt를 실제 시스템에 적용하는 경험을 할 수 있었다.

또한 수업에서 이론으로만 배웠던 오실로스코프를 실제 프로젝트에서 사용하여 신호를 측정하고 검증하였으며, 팀에서 제공한 회로도를 기반으로 범용 PCB에 직접 납땜하여 하드웨어를 제작하는 과정도 경험하였다.

프로젝트 진행 중 문제가 발생했을 때 인터넷 자료와 데이터시트를 찾아보며 원인을 분석하는 과정을 처음 경험하였고, 이후 임베디드 프로젝트를 수행할 때 데이터시트를 참고하는 습관을 갖게 되었다.

비록 GPS 기반 데이터 전달 기능은 최종 시스템에 적용하지 못했지만, ESP32 기반 Trigger 생성과 기준 신호 재동기화를 구현하고, 오실로스코프로 출력 신호를 확인했으며, 하드웨어와 소프트웨어가 함께 동작하는 임베디드 시스템 개발 과정을 경험할 수 있었다.

---

# 기술 스택

`ESP32` `Arduino IDE` `Hardware Timer` `GPIO Interrupt` `UART` `Digital Logic` `Oscilloscope` `Basler Camera` `Velodyne VLP-16`

