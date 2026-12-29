# OpenGL Journey

**C++과 OpenGL로 자체 3D 엔진을 만들고, Qt 에디터에서 내 모델을 배치하고 편집합니다.**

C++17 · OpenGL 3.3 Core · GLFW / GLAD · GLM · CMake · VS Code · Windows / macOS

**00~05 실행 예제 구현 · 06 카메라 진행 중 · 07~14 구현 예정**

| 순번 | 과정 | 직접 해볼 일 | 개념 |
| --- | --- | --- | --- |
| 00 | 환경과 빌드 | CMake로 구성, 컴파일, 실행 | [개념](lessons/00-setup/concepts.md) |
| 01 | 창과 컨텍스트 | 창 생성, 컨텍스트 연결, 이벤트 처리 | [개념](lessons/01-window-context/concepts.md) |
| 02 | 배경색과 버퍼 | 배경색 변경, 버퍼 교환 | [개념](lessons/02-color-buffers/concepts.md) |
| 03 | 도형과 셰이더 | 삼각형 그리기, 셰이더 연결 | [개념](lessons/03-triangle-shaders/concepts.md) |
| 04 | 렌더러 구조 | 렌더링 클래스 분리, 자원 수명 관리 | [개념](lessons/04-renderer-structure/concepts.md) |
| 05 | 좌표와 3D | 큐브 변환, 투영, 깊이 검사, 뒷면 제거 | [개념](lessons/05-transforms-3d/concepts.md) |
| 06 | 카메라와 입력 | 자유 시점 유지, Orbit·Pan·Zoom 추가, Camera 분리 | [개념](lessons/06-camera-input/concepts.md) |
| 07 | Qt 에디터 | Viewport에 큐브 그리기, Outliner·Details 도킹 | [개념](lessons/07-qt-editor/concepts.md) |
| 08 | 장면과 에셋 | 큐브 선택·이동, 기즈모, 실행 취소, 장면 저장·복원 | [개념](lessons/08-assets-scenes/concepts.md) |
| 09 | 메시 실험실 | 내 모델 불러오기, Content Browser에서 배치, 형상 편집·내보내기 | [개념](lessons/09-mesh-workshop/concepts.md) |
| 10 | 이미지 실험실 | 텍스처 불러오기, 채널·필터 편집, 형식별 저장 | [개념](lessons/10-image-workshop/concepts.md) |
| 11 | 재질과 조명 | 재질 속성 편집, 광원·노멀 맵·PBR 비교 | [개념](lessons/11-material-lighting/concepts.md) |
| 12 | 화면과 렌더링 효과 | 그림자, 반사, 투명도, HDR·블룸 비교 | [개념](lessons/12-rendering-effects/concepts.md) |
| 13 | 움직임과 파티클 | 키프레임 편집, 재생 제어, 파티클 실험 | [개념](lessons/13-animation-particles/concepts.md) |
| 14 | 성능 실험 | CPU·GPU 시간 측정, 인스턴싱·컬링 비교 | [개념](lessons/14-performance/concepts.md) |

첫 에디터 목표는 **두 큐브 중 하나를 선택하고 Details에서 X를 바꾸면 그 큐브만 움직이는 것**입니다.

[학습 방식](docs/learning-method.md) · [빌드·실행](docs/build.md) · [폴더 구조](docs/project-structure.md)
