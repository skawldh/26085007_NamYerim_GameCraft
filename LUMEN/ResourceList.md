# 리소스와 교체 규격

게임 그림은 제공된 PNG를 사용합니다. UI 도형과 WAV는 기존 프로젝트의 생성 리소스입니다.

## 이미지

| 경로 | 원본 크기 | 용도와 교체 시 조건 |
| --- | --- | --- |
| resource/shapes.png | 192 × 64 | UI 도형. 64 × 64 정사각형, 원, 마름모가 가로로 배치된 흰색 아틀라스 |
| resource/image/player_run.png | 256 × 64 | 64 × 64 달리기 프레임 4개를 가로 배치. 흰색을 기본으로 만들면 구간별 색조가 적용됨 |
| resource/image/sky_1.png ~ sky_4.png | 1672 × 941 | 늪지, 용암, 도시, 초원의 배경. 화면 크기에 맞춰 확대 |
| resource/image/scenery_1.png ~ scenery_4.png | 1672 × 941 | 각 구간의 패럴랙스 레이어. 투명 배경. 가로 반복 |
| resource/image/thorns.png | 1774 × 887 | 지상 가시 |
| resource/image/smoke.png | 160 × 120 | 저천장 연기 |
| resource/image/scrap.png | 128 × 64 | 도시의 고철 |
| resource/image/sign.png | 160 × 128 | 도시의 전광판. 문구는 코드에서 덧그림 |
| resource/image/umbrella.png | 160 × 128 | 도시의 반투명 우산 인파 |
| resource/image/hawk.png | 1585 × 992 | 초원의 매 |
| resource/image/trap.png | 128 × 64 | 초원의 덫 |
| resource/image/shard.png | 32 × 48 | 꿈의 조각 |
| resource/image/tree.png | 192 × 256 | 도시 후반과 초원의 나무 |
| resource/image/mailbox.png | 1341 × 1173 | 타이틀의 우편함 |

플레이어와 shapes 아틀라스는 프레임 배치를 유지해야 합니다. 가시·매·우편함은 GameView.cpp의 원본 영역 좌표를, 스크롤 배경은 SceneryBaseline 값을 새 이미지에 맞춰 조정하세요. 장애물 이미지는 투명 여백을 작게 유지하고 원본과 비슷한 실루엣으로 만들면 충돌 영역과 잘 맞습니다. 용암과 구덩이, 편지, 엔딩 방, 파티클과 UI는 코드로 그립니다.

## 소리

모두 자체 합성한 모노 PCM16 WAV, 22,050Hz입니다.

| resource/sound 아래 파일 | 용도 |
| --- | --- |
| ambient.wav | 반복 배경음 |
| jump.wav, double_jump.wav | 점프, 더블 점프 |
| slide.wav | 슬라이드 |
| collect_0.wav ~ collect_3.wav | 조각 수집. 구간 내 획득량에 따라 상승하는 음계 |
| hit.wav | 충돌 |
| transition.wav | 인트로 낙하, 구간 진입 |
| finish.wav | 목적지 도착, 엔딩 |

외부 리소스로 교체할 때는 해당 리소스의 출처와 이용 조건을 이 파일에 추가하세요.

## 실행 라이브러리

GLC2D 0.1.0.8의 NuGet 패키지 작성자는 HeesungOh이며 패키지에 MIT 라이선스가 선언되어 있습니다. DirectX 보조 DLL은 Microsoft.DXSDK.D3DX 9.29.952.8, C++ 런타임은 Visual Studio 2022의 재배포 파일입니다. 배포본의 licenses 폴더에 패키지 메타데이터, 라이선스 및 고지문을 함께 넣습니다.
