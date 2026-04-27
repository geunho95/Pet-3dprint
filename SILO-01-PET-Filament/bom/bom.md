# BOM Starter

## 기준

이 BOM은 `PETamentor2`의 구매 부품 목록을 참고하되, 현재 SILO-01의 방향인 `ESP32 + stepper puller + open-loop V1`에 맞게 재구성한 버전입니다.

### 이미 보유한 것으로 가정

- ESP32 또는 Arduino
- stepper motor
- stepper driver
- MOSFET
- 3D printer
- 기본 배선/커넥터
- 기본 볼트/너트 일부
- 12V 또는 24V power supply 중 하나

## V1에서 바로 사는 것

아래는 지금 큰 구조를 만드는 데 바로 필요한 구매 리스트입니다.

| 품목 | 수량 | 우선순위 | 메모 |
| --- | ---: | --- | --- |
| Heat block 또는 E3D V6 계열 hotend | 1 | 필수 | PETamentor2 heatblock 참고. heated die 실험 출발점 |
| Heater cartridge 12V/24V 40W | 1~2 | 필수 | 현재 보유 PSU 전압에 맞춰 구매 |
| 100K NTC thermistor | 1~2 | 필수 | 펌웨어 V0 기준 기본 센서 |
| Nozzle 1.5mm 또는 드릴 가공용 노즐 | 2~4 | 필수 | PETamentor2는 1.5mm 노즐 사용 기준 |
| 608ZZ bearing | 6pcs 이상 | 필수 | cutter + puller 공용 |
| Puller용 고무 롤러/아이들러/샤프트 부품 | 1식 | 필수 | 우리 구조의 핵심 구동부 |
| Blade / razor | 여러 개 | 필수 | cutter 소모품 |
| 4010 또는 5015 fan | 1~2 | 필수 | cooling zone |
| Metal L bracket 20x20급 | 1~2 | 권장 | heat block 고정용 참고 부품 |
| 목재판 또는 알루미늄 베이스 | 1 | 필수 | V1 bench-top 플랫폼 |
| M3 screw set | 1식 | 필수 | printed part 조립용 |
| 목재용 screw | 1식 | 필수 | 베이스 체결용 |

## V1에서 있으면 좋은 것

| 품목 | 수량 | 우선순위 | 메모 |
| --- | ---: | --- | --- |
| DC power switch | 1 | 권장 | 전원 차단 편의성 |
| Fuse holder + fuse | 1식 | 권장 | 안전성 향상 |
| PTFE guide tube 또는 저마찰 가이드 부품 | 1식 | 권장 | strip guide 정리용 |
| 추가 nozzle/die 샘플 | 여러 개 | 권장 | 조건표 만들 때 유용 |
| 예비 thermistor | 1 | 권장 | 센서 단선 대응 |
| 예비 heater cartridge | 1 | 권장 | 초기 실험 때 소모 대비 |

## 나중에 사도 되는 것

아래는 `Phase 2~4`에서 붙이면 되는 품목입니다.

| 품목 | 용도 | 메모 |
| --- | --- | --- |
| optical diameter sensor 부품 | 직경 폐루프 | V2 이후 |
| loadcell + HX711 | 장력 측정 | spooler 제어 전 |
| OLED | 현장 UI | 없어도 serial로 시작 가능 |
| encoder | puller 상태 확인 | 품질 분석용 |
| spooler motor | 자동 권취 | V1에서는 생략 가능 |
| dancer arm 부품 | 장력 버퍼 | spooler 추가 시 |

## PETamentor2에서 참고했지만 우리 V1에서는 대체하는 것

| PETamentor2 부품 | 우리 선택 | 이유 |
| --- | --- | --- |
| Thermocontroller 12V 500C | ESP32 + MOSFET + thermistor | 이미 펌웨어 V0 방향으로 진행 중 |
| 12V 7RPM DC spool motor | 나중에 구매 | V1은 spooler 없이 시작 |
| PWM DC motor regulator | 나중에 구매 또는 불필요 | spooler를 붙일 때만 검토 |
| N20 300RPM cutter motor | 현재 생략 | 초기엔 수동 cutter 또는 단순 조절형으로 충분 |
| Color mains switch | DC 전원 스위치로 대체 가능 | 구조 단순화 |
| M8 threaded rod | 선택 구매 | 설계에 따라 printed rod/대체 부품 가능 |

## 지금 당장 주문 추천 묶음

### 1차 주문

이건 거의 바로 주문해도 됩니다.

- heat block 또는 E3D V6 hotend 1개
- heater cartridge 40W 2개
- 100K NTC thermistor 2개
- 1.5mm nozzle 또는 가공용 spare nozzle 2~4개
- 608ZZ bearing 6~10개
- blade/razor 세트
- 4010 또는 5015 fan 1~2개
- M3 screw assortment
- 목재 screw
- L bracket 1~2개

### 2차 주문

기구 배치가 잡힌 뒤 주문하면 됩니다.

- puller roller/idleler 구체 부품
- 베이스 판재
- guide tube/guide hardware
- 추가 die/nozzle 샘플

### 3차 주문

직경 안정화 단계에서 추가합니다.

- optical diameter sensor 관련 부품
- loadcell + HX711
- spooler motor

## 메모

- PSU는 이미 보유 중이면 새로 살 필요가 없습니다.
- heater는 PSU 전압과 반드시 맞춰야 합니다.
- V1 핵심은 `cutter -> heated die -> cooling -> puller` 라인 완성이라서, spooler 관련 부품은 뒤로 미루는 편이 맞습니다.
- PETamentor2는 단순한 아날로그/독립 제어 지향이고, SILO-01은 제어기 커스텀 지향이라 전장 부품은 그대로 따라 사지 않는 게 좋습니다.
