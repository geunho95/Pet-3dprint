# SILO-01 Architecture

## 한 줄 목표

`PET 병 스트립을 안정적으로 1.75mm 필라멘트로 재성형하는 소형 pulltrusion 장비`

## V1에서 반드시 달성할 것

- 수동 세팅 기준으로 PET 스트립을 연속 통과시킬 수 있다
- 목표 직경 1.75mm 근처로 반복 생산할 수 있다
- 온도, pull speed, fan 설정을 재현 가능하게 기록할 수 있다
- 5m 연속 생산 테스트를 다시 해도 조건 재현이 가능하다

## V1에서 일부러 하지 않을 것

- 처음부터 완전 자동 직경 폐루프
- 처음부터 복잡한 spooler 동기화
- 병 종류가 달라도 자동 보정되는 범용 장비

V1의 핵심은 "잘 나오는 조건을 찾는 실험기"입니다. 자동화는 그 다음입니다.

## 성공 기준

### 최소 성공

- PET 스트립이 끊기지 않고 hotend/heated die를 통과한다
- 온도가 흔들려도 안전 차단 없이 안정적으로 유지된다
- puller가 stall 없이 일정 속도로 동작한다

### 목표 성공

- 1.75mm +/- 0.10mm 범위로 5m 연속 생산
- 테스트 로그로 조건 차이를 비교 가능

### 최종 지향

- 직경 센서 폐루프 포함 1.75mm +/- 0.05mm
- 10m 이상 연속 권취

## 큰 구조

SILO-01은 아래 6개 블록으로 나눠서 설계합니다.

### 1. Material Prep

- bottle selection
- label/glue removal
- drying
- bottle cutting

여기서 실패하면 뒤가 다 흔들립니다. 실제로는 기계보다 원재료 편차 관리가 더 중요합니다.

### 2. Forming Line

- strip guide
- heated die / hotend
- cooling zone
- puller

이 블록이 V1의 핵심입니다. 우선 spooler 없이도 이 구간이 안정적이어야 합니다.

### 3. Motion Layer

- puller motor
- optional spooler motor
- optional dancer arm

원칙:

- `puller`가 직경을 결정
- `spooler`는 감기만 한다
- `spooler`가 당기면 품질이 망가진다

### 4. Control Layer

- temperature sensing
- heater control
- puller speed control
- fan control
- safety shutdown

이 레이어는 이미 V0 펌웨어 구조로 시작해둔 상태입니다.

### 5. Sensing and Data

- thermistor
- manual diameter measurement
- later: optical diameter sensor
- CSV logging

직경 센서는 V2부터 붙여도 됩니다. V1은 수동 측정 + 로그만으로 충분합니다.

### 6. Operator Workflow

- start checklist
- run settings
- test log
- result review

이 프로젝트는 장비만 만드는 게 아니라 "재현 가능한 공정"을 만드는 일입니다.

## 시스템 흐름

```text
Bottle Prep
  -> Cutter
  -> Strip Guide
  -> Heated Die
  -> Cooling
  -> Puller
  -> Buffer / Manual Collection
  -> Later: Spooler
```

```text
Thermistor
  -> Temperature Controller
  -> Heater PWM

Serial Commands
  -> Setpoints
  -> Puller Speed / Fan / Start-Stop

Telemetry
  -> CSV Log
  -> Test Notes
```

## 우리가 채택할 상위 방향

### 기구

- 시작 구조는 단순한 bench-top 장비
- 플랫폼은 목재 또는 알루미늄 베이스
- hotend, puller, fan의 상대 위치를 조정 가능하게 설계

### 전장

- ESP32 중심
- 히터, fan, step/dir puller를 분리 제어
- e-stop과 safety fault는 처음부터 포함

### 운영

- 초반에는 spooler를 필수로 두지 않는다
- 수동 수집 또는 매우 느린 보조 감기부터 시작
- 먼저 좋은 공정 조건표를 만든다

## 단계별 구조

### Phase 1. Open Loop Maker

- cutter
- heated die
- puller
- fan
- ESP32 V0 controller
- test logging

산출물:

- "필라멘트가 나온다"
- "반복 가능한 세팅이 있다"

### Phase 2. Stable Process Maker

- bottle type별 조건표
- strip width별 조건표
- nozzle / die별 조건표
- 5m 연속 테스트

산출물:

- "어떤 병과 어떤 세팅이 잘 되는지 안다"

### Phase 3. Measured Process Maker

- optical diameter sensor
- real-time CSV
- calibration jig

산출물:

- "지금 직경이 어떻게 흔들리는지 보인다"

### Phase 4. Closed Loop Maker

- diameter feedback
- limited pull-speed correction
- later: dancer-arm spooler

산출물:

- "직경을 자동으로 붙잡는다"

## 지금 당장 할 구조적 결정

지금은 세부 부품보다 아래 4가지를 먼저 고정하는 게 좋습니다.

1. V1은 `spooler 없는 open-loop 장비`로 본다
2. 기준 보드는 `ESP32`로 고정한다
3. 기준 기구는 `cutter -> heated die -> cooling -> puller` 순서로 단순화한다
4. 성공 기준은 `1.75mm +/- 0.10mm, 5m 연속 생산`으로 둔다

## 다음 작업

이 구조 기준으로 다음 문서/작업을 이어가면 됩니다.

1. V1 BOM 확정
2. V1 기구 블록도와 배치 스케치
3. 실제 보유 부품 기준 핀맵 확정
4. Stage 0/1 테스트 체크리스트 상세화
