# Safety

## 필수 하드웨어 안전

- 히터 주변은 내열 부품으로 구성
- MOSFET 방열 확보
- 전원선 규격 확인
- 퓨즈 사용 권장
- 환기 확보
- 무인 장시간 가열 금지

## 소프트웨어 차단 조건

펌웨어 V0는 아래 조건을 fault로 취급합니다.

- thermistor 입력 이상
- absolute over temperature
- target 대비 과열
- heater on 상태에서 온도 상승 부족
- heater off 상태에서 비정상 온도 상승
- emergency stop 입력

fault가 걸리면 heater와 puller를 정지시키고 `CLEAR` 명령 전까지 재시작하지 않습니다.
