# SILO-01 PET Filament Machine

사일로랩 / 2026.04

PET병을 1.75mm 필라멘트로 변환하는 DIY pulltrusion 장비. petalot-v1.1 기반으로 전자부를 ESP32-C6 + ESP-IDF로 재설계.

---

## 하드웨어

| 항목 | 사양 |
|---|---|
| MCU | Waveshare ESP32-C6-LCD-1.47 |
| 디스플레이 | ST7789 1.47" 172×320 (온보드) |
| 모터 | Nema17 17HS3401S |
| 드라이버 | DRV8825 (1/16 microstep, Vref=0.52V) |
| 핫엔드 | E3D V6 호환 Short All Metal (12V 50W) |
| 전원 | 12V 5A + 벅컨버터 12V→3.3V |

## GPIO

| GPIO | 기능 |
|---|---|
| GPIO0 | STEP 펄스 (DRV8825) |
| GPIO5 | 히터 PWM (FET 모듈) |
| GPIO4 | 써미스터 ADC |
| GPIO18 | 리밋 스위치 (장력 감지) |
| DIR | 3.3V 하드와이어 (CW 고정) |
| EN | GND 하드와이어 (항상 활성) |

온보드 점유 핀: 6,7,14,15,21,22 (ST7789), 8 (WS2812), 9 (BOOT)

## 폴더 구조

```text
SILO-01-PET-Filament/
  README.md
  docs/
    architecture.md
    references.md
    safety.md
  bom/
    bom.md
  firmware/
    pet_machine/          ← 현재 작업 (ESP-IDF)
      CMakeLists.txt
      main/
        main.c
        motor.c / motor.h
        heater.c / heater.h     (예정)
        thermistor.c / thermistor.h (예정)
        display.c / display.h   (예정)
        web.c / web.h           (예정)
    silo01-controller/    ← 구버전 (Arduino/PlatformIO, 참고용)
```

## 펌웨어 빌드

ESP-IDF v5.x 필요.

```bash
cd firmware/pet_machine
idf.py set-target esp32c6
idf.py build
idf.py flash monitor
```

## 진행 현황

- [x] 레퍼런스 프로젝트 선정 (petalot v1.1)
- [x] 하드웨어 부품 선정 및 주문
- [x] DRV8825 Vref 설정 (0.52V → 1.04A)
- [x] GPIO 배정 확정
- [x] ESP-IDF 모터 테스트 코드 작성
- [ ] 모터 동작 확인
- [ ] 써미스터 온도 읽기
- [ ] PID 히터 제어
- [ ] LVGL 디스플레이 UI
- [ ] WebSocket 웹 제어
- [ ] 기구 조립 및 첫 압출 테스트

## 레퍼런스

| 프로젝트 | 링크 | 비고 |
|---|---|---|
| petalot v1.1 | https://github.com/otenmas/petalot-v1.1 | 메인 레퍼런스 |
| Polyformer | https://github.com/Reiten966/Polyformer | 기구 설계 |
| Petamentor2 | https://petamentor2.com | 커뮤니티/튜토리얼 |
