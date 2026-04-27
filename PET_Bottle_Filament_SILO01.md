# PET Bottle → 3D Printer Filament Machine: SILO-01 Project Plan

목표: PET병을 잘라 만든 스트립을 가열 노즐로 통과시켜 1.75mm 필라멘트로 재성형하는 장비를 만든다. 3D프린터와 기본 피지컬 컴퓨팅 부품은 이미 보유하고 있다는 전제로, 추가 구매 비용을 최소화하면서 출력 품질을 우선한다.

---

## 0. 결론

추천 베이스는 **PET-to-Filament / Petamentor2 / Petalot 하이브리드**다.

- 기본 구조: `PET-to-Filament` 프로젝트 참조
- 핵심 메커니즘: Petamentor2 계열의 스트립 공급 + 핫엔드 통과 + 풀러
- 참고 프로젝트: `Petalot`, `TheRecreator3D`, `PETRecyclerController`
- 최종 방향: 단순 오픈소스 복제보다 **직경 폐루프 제어 + 장력 안정화 + 자동 권취**를 붙인 SILO-01 버전

이유:

1. PET병 스트립 방식은 파쇄/펠릿 압출보다 구조가 단순하다.
2. 이미 보유한 스텝모터, Arduino/ESP32, MOSFET, PSU를 그대로 쓸 수 있다.
3. Codex가 도와주기 좋은 영역이 많다: 펌웨어, PID, 센서 캘리브레이션, 로깅, 웹 UI.
4. 단순히 “나오는” 장비가 아니라 필라멘트 직경 안정성을 개선하는 장비로 확장 가능하다.

---

## 1. 참고 프로젝트

### 1.1 PET-to-Filament

- GitHub: https://github.com/OrgovanGeza/PET-to-Filament
- 설명: PET병을 3D프린터 필라멘트로 바꾸는 장비 제작 기록. Petamentor2, Mak3D bearing cutter, Petalot의 장점을 섞는 방향.
- 추천 역할: **SILO-01의 기본 레이아웃 참고**

### 1.2 Petalot

- GitHub: https://github.com/function3d/petalot
- 설명: PET Bottle To 3D Filament. STLs, BOM, electronics, bottle cutter 자료가 있는 오픈소스 프로젝트.
- 추천 역할: **핫엔드/커터/구동부 참고**

### 1.3 TheRecreator3D

- GitHub: https://github.com/joshuartaylor/TheRecreator3D
- Hackaday: https://hackaday.io/project/185867-the-recreator-3d-make-recycled-pet1-3d-filament
- 설명: PET #1 병을 스트립으로 만들어 필라멘트로 변환하는 DIY 프로젝트.
- 추천 역할: **전체 흐름과 단순화된 제작 방식 참고**

### 1.4 PETRecyclerController

- GitHub: https://github.com/mklements/PETRecyclerController
- 설명: PET bottle recycler용 Arduino 기반 컨트롤러.
- 추천 역할: **컨트롤러 구조 참고**

---

## 2. SILO-01 목표 스펙

### 2.1 1차 목표

| 항목 | 목표 |
|---|---:|
| 필라멘트 직경 | 1.75mm |
| 직경 편차 | ±0.05mm 이내 |
| 온도 안정성 | ±1~2°C |
| 구동 방식 | 스텝모터 풀러 |
| 제어 보드 | Arduino Nano / ESP32 중 택1 |
| 재료 | 투명 PET #1 병 우선 |
| 구조 | 3D프린트 파트 + 알루미늄 프로파일/목재 베이스 가능 |

### 2.2 2차 목표

| 항목 | 목표 |
|---|---:|
| 직경 폐루프 제어 | 광학 센서 기반 |
| 장력 제어 | dancer arm 또는 로드셀 기반 |
| 자동 권취 | 독립 스풀러 모터 |
| 데이터 로깅 | CSV / Serial / Web UI |
| 제어 UI | OLED 또는 웹 대시보드 |

---

## 3. 전체 구조

```text
PET Bottle
   ↓
Bottle Cutter
   ↓
PET Strip
   ↓
Pre-guide / Tension Guide
   ↓
Heated Forming Nozzle / Hotend
   ↓
Cooling Zone
   ↓
Diameter Sensor
   ↓
Capstan Puller
   ↓
Dancer Arm / Tension Buffer
   ↓
Auto Spooler
```

핵심은 압출이라기보다 **heated redraw / pulltrusion**에 가깝다. PET 스트립을 완전히 녹여 밀어내는 것이 아니라, 열로 부드럽게 만든 뒤 구멍을 통과시키고 당기는 속도로 직경을 잡는다.

---

## 4. 추가 구매 예상 BOM

이미 보유 중이라고 가정:

- 스텝모터
- 스텝모터 드라이버
- Arduino / ESP32
- MOSFET
- 12V/24V 파워서플라이
- 배선/커넥터
- 기본 볼트/너트
- 3D프린터

### 4.1 필수 구매품

| 품목 | 수량 | 예상가 |
|---|---:|---:|
| E3D V6 계열 hotend clone 또는 heater block | 1 | ₩5,000~20,000 |
| 히터 카트리지 24V 40W | 1~2 | ₩2,000~6,000 |
| NTC thermistor 또는 PT100 계열 센서 | 1~2 | ₩2,000~10,000 |
| 황동/스테인리스 노즐 또는 커스텀 다이 | 여러 개 | ₩3,000~20,000 |
| 베어링/풀리/고무롤러 | 필요분 | ₩10,000~30,000 |
| 절단용 칼날/면도날 | 필요분 | ₩2,000~10,000 |
| 팬 4010/5015 | 1~2 | ₩3,000~10,000 |

예상 추가 비용: **₩30,000~80,000**

### 4.2 품질 개선 옵션

| 품목 | 용도 | 예상가 |
|---|---|---:|
| 광학 직경 센서 DIY 부품 | 직경 폐루프 | ₩10,000~50,000 |
| 로드셀 + HX711 | 장력 측정 | ₩5,000~15,000 |
| OLED LCD | 현장 UI | ₩3,000~10,000 |
| 엔코더 | 풀러 실속/회전 확인 | ₩5,000~20,000 |
| SSR 또는 고품질 MOSFET | 히터 안정성 | ₩5,000~20,000 |

품질 개선 포함 예상 추가 비용: **₩60,000~150,000**

---

## 5. 기구 설계 방향

### 5.1 Bottle Cutter

요구사항:

- 스트립 폭 조절 가능
- 칼날 고정 강성 중요
- PET병 두께 편차를 흡수할 수 있어야 함
- 일정 폭 스트립이 필라멘트 직경 안정성에 직접 영향

권장:

- 초반에는 Petalot / PET-to-Filament 계열 커터 그대로 사용
- 이후 폭 조절형 커터로 개조

관리 변수:

```text
strip_width
strip_thickness
strip_tension
cutting_angle
blade_wear
```

### 5.2 Heating/Forming Head

요구사항:

- PET 스트립이 타지 않고 부드러워지는 온도창 확보
- 노즐 입구에서 스트립이 접히거나 찢기지 않아야 함
- 노즐 내부 마찰 최소화

초기 접근:

- E3D V6 스타일 heat block 사용
- 1.75mm보다 약간 큰 다이/노즐부터 테스트
- 최종 직경은 노즐 구멍만이 아니라 pull speed와 온도에 의해 결정됨

주의:

- PET는 수분에 민감하다.
- 병 세척 후 완전 건조 필요.
- 과열 시 기포, 탄화, 냄새, 취성 증가 가능.

### 5.3 Puller

요구사항:

- 필라멘트를 일정 속도로 당겨야 함
- hotend 직후가 아니라 냉각 이후에 당기는 편이 안정적
- 롤러 압력이 너무 강하면 필라멘트가 찌그러짐

권장 구조:

- NEMA17 + 고무 롤러 2개
- 한쪽은 구동, 한쪽은 스프링 텐션 아이들러
- microstep 사용
- 속도 단위는 mm/s로 관리

### 5.4 Cooling Zone

요구사항:

- 노즐 통과 직후 너무 빨리 식히면 내부 응력 가능
- 너무 늦게 식히면 직경이 무너짐

초기 접근:

- 4010/5015 팬 약하게 사용
- 팬 PWM 제어
- 노즐에서 센서까지 거리 조절 가능하게 설계

### 5.5 Spooler

요구사항:

- 스풀러가 필라멘트를 직접 강하게 당기면 안 됨
- puller와 spooler 사이에 dancer arm 또는 느슨한 버퍼 필요

권장:

- puller가 직경을 결정
- spooler는 남는 필라멘트를 감기만 함
- dancer arm 각도로 spooler 속도 제어

---

## 6. 제어 시스템

### 6.1 최소 제어

입력:

- thermistor
- set temperature
- pull speed knob 또는 serial command

출력:

- heater PWM
- puller stepper speed
- fan PWM

로직:

```text
temperature PID → heater PWM
fixed pull speed → stepper pulse
fan speed fixed or manual
```

### 6.2 추천 제어

입력:

- thermistor
- diameter sensor
- dancer arm sensor or loadcell
- puller encoder optional

출력:

- heater PWM
- puller stepper speed
- fan PWM
- spooler speed

로직:

```text
Temperature PID:
  target_temp - measured_temp → heater_pwm

Diameter PID:
  target_diameter - measured_diameter → puller_speed_adjust

Tension / Dancer Control:
  target_arm_position - measured_arm_position → spooler_speed
```

### 6.3 제어 우선순위

1. 온도 안정화
2. puller 속도 안정화
3. 직경 센서 캘리브레이션
4. 직경 폐루프
5. 장력/스풀러 폐루프

처음부터 모든 폐루프를 켜면 디버깅이 어려워진다.

---

## 7. Codex 작업 분해

### 7.1 Firmware V0

목표:

- 온도 읽기
- PID 히터 제어
- 스텝모터 속도 제어
- 시리얼 명령 처리

Codex 프롬프트:

```text
Arduino Nano 또는 ESP32 기준으로 PET bottle filament maker용 펌웨어를 작성해줘.
기능은 다음과 같아.
1. NTC thermistor로 hotend 온도를 읽는다.
2. PID로 heater MOSFET PWM을 제어한다.
3. NEMA17 stepper motor를 일정 mm/s 속도로 구동한다.
4. Serial command로 target temperature, pull speed, fan speed를 변경한다.
5. safety: 온도 센서 오류, 과열, thermal runaway 의심 시 heater off.
코드는 PlatformIO 기준으로 작성해줘.
```

### 7.2 Firmware V1

목표:

- 직경 센서 입력 추가
- pull speed 자동 보정
- CSV 로깅

Codex 프롬프트:

```text
기존 PET filament maker 펌웨어에 diameter sensor 입력을 추가해줘.
센서는 analog input으로 들어온다고 가정하고, calibration table을 통해 mm 단위 직경으로 변환해줘.
제어는 target diameter 1.75mm 기준 PID로 puller stepper speed를 미세 조정한다.
Serial output은 timestamp,temp,target_temp,diameter,target_diameter,pull_speed,heater_pwm 형식 CSV로 출력해줘.
```

### 7.3 Firmware V2

목표:

- dancer arm / loadcell 기반 spooler 제어
- spooler가 puller를 방해하지 않게 함

Codex 프롬프트:

```text
PET filament maker에 auto spooler 제어를 추가해줘.
Puller는 필라멘트 직경을 결정하는 메인 구동부이고, spooler는 dancer arm 위치를 유지하는 보조 구동부야.
Dancer arm position은 analog input으로 들어오고, target position을 유지하도록 spooler motor speed를 제어해줘.
spooler가 너무 강하게 당기지 않도록 max speed와 acceleration limit를 넣어줘.
```

### 7.4 Web UI / Logger

Codex 프롬프트:

```text
ESP32 기반 PET filament maker용 간단한 웹 대시보드를 만들어줘.
표시 항목:
- current temperature
- target temperature
- measured diameter
- target diameter
- puller speed
- heater PWM
- spooler speed
조작 항목:
- target temperature
- target diameter
- pull speed base
- fan speed
- start/stop
CSV log 다운로드 기능도 추가해줘.
```

---

## 8. 테스트 플랜

### 8.1 Stage 0: 안전 테스트

- 히터만 연결
- 온도 센서 정상 확인
- MOSFET 발열 확인
- thermal runaway 차단 테스트
- 목표 온도 도달 후 ±2°C 유지 확인

통과 기준:

```text
target 230°C에서 10분간 안정 유지
온도 센서 분리 시 heater off
과열 조건에서 heater off
```

### 8.2 Stage 1: 공회전 테스트

- 스트립 없이 puller 구동
- 속도 변경
- 장시간 구동
- 롤러 슬립 확인

통과 기준:

```text
30분 이상 stepper stall 없음
속도 변경 정상
롤러 편심/진동 과도하지 않음
```

### 8.3 Stage 2: PET 스트립 통과 테스트

- PET병 스트립 수동 공급
- 노즐 통과 여부 확인
- 끊김/걸림 확인

기록 변수:

```text
bottle_type
strip_width
strip_thickness
temperature
pull_speed
result_diameter
surface_quality
```

### 8.4 Stage 3: 직경 안정화 테스트

- 1m 단위로 직경 측정
- 캘리퍼스로 여러 지점 측정
- 온도/pull speed 관계 기록

통과 기준:

```text
1.75mm ±0.10mm 이내 5m 연속 생산
```

### 8.5 Stage 4: 폐루프 적용

- 직경 센서 캘리브레이션
- PID 낮은 gain부터 시작
- pull speed 조정 범위 제한

초기 PID 원칙:

```text
P만 사용 → 안정성 확인
I 천천히 추가
D는 노이즈 크면 사용하지 않음
```

통과 기준:

```text
1.75mm ±0.05mm 이내 10m 연속 생산
```

---

## 9. 주요 공정 변수

### 9.1 PET병 변수

- 병 재질: PET #1 우선
- 병 색상: 투명 우선
- 라벨/접착제 제거
- 세척 후 완전 건조
- 병 몸통의 두께 균일한 구간만 사용
- 목 부분과 바닥 부분은 제외

### 9.2 스트립 변수

- 폭이 넓으면 재료 공급량 증가
- 폭이 좁으면 끊김 가능성 증가
- 두께가 두꺼운 병은 온도/속도 다르게 필요

초기 테스트값:

```text
strip_width: 6mm, 7mm, 8mm, 9mm
pull_speed: low부터 시작
hotend_temp: 220~260°C 구간 실험
```

### 9.3 온도 변수

- 낮음: 필라멘트 형성 불안정, 표면 거침, 끊김
- 적정: 투명도 유지, 일정 직경
- 높음: 기포, 갈변, 냄새, 취성 증가

### 9.4 속도 변수

- pull speed 증가: 직경 감소 경향
- pull speed 감소: 직경 증가 경향
- spooler 속도가 puller를 당기면 직경 제어 망가짐

---

## 10. 안전

필수:

- 히터 주변 내열 구조
- 전원선 굵기 확인
- MOSFET 방열
- 퓨즈 권장
- 과열 차단 코드
- 환기
- 사람이 없는 상태에서 장시간 가열 금지

소프트웨어 안전 조건:

```text
if thermistor disconnected → heater off
if measured_temp > target + 30°C → heater off
if temp not rising while heater on → heater off
if temp rising while heater off → error
if emergency stop pressed → all motors off, heater off
```

---

## 11. 추천 개발 순서

### Sprint 1: 베이스 장비 제작

- PET-to-Filament / Petalot 구조 비교
- bottle cutter 출력
- hotend mount 출력
- puller 출력
- 최소 펌웨어 작성

결과물:

```text
수동 세팅으로 PET 스트립을 필라멘트 형태로 뽑기
```

### Sprint 2: 안정화

- 스트립 폭별 테스트
- 온도별 테스트
- pull speed별 테스트
- 직경 표 기록

결과물:

```text
가장 안정적인 bottle type / strip width / temp / speed 조합 찾기
```

### Sprint 3: 직경 센서

- 센서 구조 설계
- 캘리브레이션 지그 제작
- 실시간 직경 로깅

결과물:

```text
실시간 diameter graph 확보
```

### Sprint 4: 폐루프 제어

- diameter PID 적용
- pull speed 자동 보정
- CSV 로그 분석

결과물:

```text
1.75mm ±0.05mm 목표
```

### Sprint 5: 권취/장력

- dancer arm 설계
- spooler 제어
- 장시간 생산 테스트

결과물:

```text
10m 이상 연속 권취
```

---

## 12. 폴더 구조 제안

```text
SILO-01-PET-Filament/
  README.md
  docs/
    references.md
    test-log-template.md
    safety.md
  firmware/
    silo01-controller/
      platformio.ini
      src/
        main.cpp
        temperature.cpp
        motor.cpp
        diameter_sensor.cpp
        spooler.cpp
        serial_commands.cpp
  cad/
    bottle-cutter/
    hotend-mount/
    puller/
    spooler/
    sensor-jig/
  logs/
    test_001.csv
    test_002.csv
  bom/
    bom.md
```

---

## 13. 테스트 로그 템플릿

```markdown
# Test Log

## Test ID
SILO01-T001

## Date
YYYY-MM-DD

## Bottle
- Brand:
- Material mark:
- Color:
- Thickness:
- Washed/dried:

## Strip
- Width:
- Thickness:
- Cutter type:

## Machine Settings
- Hotend temp:
- Pull speed:
- Fan speed:
- Nozzle/die size:
- Distance nozzle to puller:

## Result
- Average diameter:
- Min diameter:
- Max diameter:
- Surface quality:
- Bubbles:
- Brittleness:
- Breakage:

## Notes

## Next Change
```

---

## 14. 냉정한 리스크

1. **직경 안정성은 생각보다 어렵다.**
   - 단순히 구멍 크기만으로 1.75mm가 결정되지 않는다.
   - 스트립 폭, 온도, 당김 속도, 냉각이 같이 결정한다.

2. **PET병 원료 편차가 크다.**
   - 브랜드/병 형태/두께에 따라 조건이 달라진다.

3. **수분 관리가 중요하다.**
   - 기포와 취성 문제 가능성이 있다.

4. **스풀러가 품질을 망칠 수 있다.**
   - 스풀러가 직접 잡아당기면 직경이 흔들린다.
   - 반드시 puller와 spooler 역할을 분리해야 한다.

5. **처음부터 폐루프를 넣으면 디버깅이 어려워진다.**
   - manual stable → logging → closed loop 순서로 가야 한다.

---

## 15. 최종 추천 사양

SILO-01 v1:

```text
Base: PET-to-Filament / Petamentor2 style
Cutter: adjustable bearing cutter
Heating: E3D V6 style hotend or custom heated die
Controller: ESP32 preferred
Puller: NEMA17 capstan puller
Sensor: optional optical diameter sensor
Spooler: dancer-arm-controlled spooler
UI: serial first, web UI later
```

첫 목표:

```text
수동 제어로 1.75mm ±0.10mm, 5m 연속 생산
```

최종 목표:

```text
폐루프 제어로 1.75mm ±0.05mm, 10m 이상 연속 생산
```

---

## 16. 바로 시작할 작업

1. PET-to-Filament, Petalot, TheRecreator3D STL/BOM 확인
2. bottle cutter 먼저 출력
3. hotend mount와 puller 구조 선택
4. 최소 펌웨어 작성
5. PET병 3~5종 수집
6. 스트립 폭 6/7/8/9mm로 테스트
7. 온도/속도/직경 로그 작성

---

## 17. Codex 첫 작업 지시문

```text
이 프로젝트는 PET병을 잘라 만든 스트립을 hotend/heated die로 통과시켜 1.75mm 3D프린터 필라멘트로 만드는 장비다.

기본 방향:
- PET-to-Filament / Petalot / Recreator3D를 참고하되 SILO-01 커스텀 장비로 만든다.
- 초기 버전은 Arduino Nano 또는 ESP32 + thermistor + heater MOSFET + NEMA17 puller + fan 제어만 한다.
- 이후 optical diameter sensor와 dancer-arm spooler를 추가한다.

우선 PlatformIO 기반 펌웨어 골격을 만들어줘.
필수 기능:
1. thermistor 온도 읽기
2. PID heater control
3. stepper puller speed control
4. fan PWM control
5. serial command parser
6. safety shutdown
7. CSV logging

코드는 모듈화해서 main.cpp, temperature, motor, serial_commands, safety 파일로 나눠줘.
```
