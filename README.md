# 스마트 냉온 컵홀더 (디바이스마트 ICT 융합 프로젝트 공모전)

차량 전원으로 동작하는 냉·온 기능 + 자동 가변 그립 컵홀더.

## 주요 기능
- **냉각/온열**: 펠티어 소자(TEC1-12706) + L293D H-브리지로 극성 전환, 히트싱크·쿨링팬 방열
- **자동 가변 그립**: MAX14870 DC 모터 드라이버 + INA219 전류 센서로 과전류(컵 접촉) 감지 시 정지
- **전원**: 차량 12V 직결, LM7805 레귤레이터
- **MCU**: ATmega328 (Arduino)

## 구성
| 경로 | 내용 |
|---|---|
| `firmware/smart_cupholder.ino` | 최종 펌웨어 |
| `hardware/cupholder.kicad_sch` | KiCad 회로도 |
| `hardware/parts_list.txt` | 사용 부품 및 디바이스마트 상품번호 |
| `docs/images/` | 전체 회로도, 시스템 구성도, 3D 모델링, 조립·테스트 사진 |

![전체 회로도](docs/images/전체%20회로도.png)
