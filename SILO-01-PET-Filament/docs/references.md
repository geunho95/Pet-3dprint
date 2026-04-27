# References

SILO-01은 단일 프로젝트를 그대로 복제하기보다, 각 프로젝트의 강점을 조합하는 방식이 더 적합합니다.

## 핵심 레퍼런스

### 1. Petalot

- URL: https://github.com/function3d/petalot
- 강점:
  - BOM, schematic, firmware, bottle cutter 자료가 한곳에 모여 있음
  - 저장소에 `Firmware`, `Schematic`, `BOM.md`가 함께 있음
  - 전장 참고 출발점으로 가장 좋음
- SILO-01에서 가져올 것:
  - 전체 부품 구성
  - bottle cutter 쪽 아이디어
  - 기본 전장 분해 방식

### 2. PET-to-Filament

- URL: https://github.com/OrgovanGeza/PET-to-Filament
- 강점:
  - 여러 선행 프로젝트를 섞어서 실제 빌드한 하이브리드 예시
  - `Petalot files`, `Petamentor2 files`, `Bottle cutter` 자료를 함께 묶어둠
  - 실사용자 관점의 배치와 제작 흐름이 잘 드러남
- SILO-01에서 가져올 것:
  - 베이스 레이아웃
  - pulltruder 배치 감각
  - 제작 순서와 조립 체크포인트

### 3. PETamentor2

- URL: https://petamentor2.com/
- 강점:
  - 조립 튜토리얼, wiring, parts, FAQ가 잘 정리돼 있음
  - cutter, puller, heat block, thermocontroller 배치가 비교적 단순함
  - 초기 시행착오를 줄이기 좋은 출발점
- SILO-01에서 가져올 것:
  - 기구의 단순한 기본 구조
  - hotend 및 puller 위치 관계
  - 초기 수동 운용 관점의 안전한 출발점

### 4. TheRecreator3D

- URL: https://github.com/joshuartaylor/TheRecreator3D
- URL: https://hackaday.io/project/185867-the-recreator-3d-make-recycled-pet1-3d-filament
- 강점:
  - build files, guides, spooler designs 등 운영 자료가 분리돼 있음
  - 전체 제작 흐름과 사용자 운영 경험을 이해하기 좋음
- SILO-01에서 가져올 것:
  - spooler/운용 파트 참고
  - 사용자 가이드 문서 구성 방식

### 5. PETRecyclerController

- URL: https://github.com/mklements/PETRecyclerController
- 강점:
  - Arduino 기반 컨트롤러 분리 예시
  - 기계 전체보다 제어기 쪽을 보기 좋음
- SILO-01에서 가져올 것:
  - 제어 소프트웨어 분리 방식
  - 센서/히터/모터 상태 관리 관점

## 추천 활용 방식

SILO-01은 아래처럼 역할을 나눠 참조하는 게 가장 현실적입니다.

| 영역 | 1순위 레퍼런스 | 보조 레퍼런스 | 메모 |
| --- | --- | --- | --- |
| 전체 레이아웃 | PET-to-Filament | PETamentor2 | 하이브리드 조립 감각 참고 |
| cutter | Petalot | PETamentor2 | 초기엔 검증된 구조 우선 |
| forming head | PETamentor2 | PET-to-Filament | 단순 구조로 시작 |
| 전장/배선 | Petalot | PETamentor2 | 회로/부품 정리 참고 |
| 컨트롤러 | PETRecyclerController | Petalot | ESP32 기준으로 커스텀 |
| spooler 운영 | TheRecreator3D | PETamentor2 | puller와 분리된 보조 장치로 취급 |

## SILO-01의 선택

문서와 현재 구현 방향을 합치면, SILO-01의 베이스는 아래처럼 잡는 것이 좋습니다.

- 기구 베이스: `PET-to-Filament + PETamentor2`
- 전장 참고: `Petalot`
- 제어 철학: `PETRecyclerController`를 참고하되 ESP32로 재구성
- 운영/가이드 감각: `TheRecreator3D`

## 설계 우선순위

현재 V0와 상위 구조는 아래 우선순위를 기준으로 잡습니다.

1. 안정적으로 PET 스트립을 통과시키는 물리 구조
2. 온도 안정화
3. puller 속도 안정화
4. 테스트 로그 체계
5. 직경 센서 확장성 확보
6. spooler 분리 제어
