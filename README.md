# OpenGL Journey

**그림으로 이해하고, 직접 편집하고 저장하며 만드는 나만의 렌더링 도구.**

C++17 · OpenGL 3.3 Core · GLFW / GLAD · CMake · VS Code  
Windows + macOS 공통 소스 · Qt는 기능을 익힌 뒤 통합

| 순번 | 과정 | 직접 해볼 일 | 개념 |
| --- | --- | --- | --- |
| 00 | 환경과 빌드 | CMake, 컴파일, 실행 | [개념](lessons/00-setup/concepts.md) |
| 01 | 창과 컨텍스트 | 창 생성, 컨텍스트, 이벤트 | [개념](lessons/01-window-context/concepts.md) |
| 02 | 배경색과 버퍼 | 색 변경, 버퍼 교환 | [개념](lessons/02-color-buffers/concepts.md) |
| 03 | 도형과 셰이더 | 삼각형·사각형, 보간, 시간 변화 | [개념](lessons/03-triangle-shaders/concepts.md) |
| 04 | 렌더러 구조 | 함수·클래스 분리, 자원 수명 | [개념](lessons/04-renderer-structure/concepts.md) |
| 05 | 좌표와 3D | 이동·회전·확대, 투영, 깊이 | [개념](lessons/05-transforms-3d/concepts.md) |
| 06 | 카메라와 입력 | 이동, 회전, 줌, 여러 시점 | [개념](lessons/06-camera-input/concepts.md) |
| 07 | 이미지 | 여러 형식 열기·저장, 채널, 편집, 필터 | [개념](lessons/07-image-workshop/concepts.md) |
| 08 | 메시 | 여러 형식 열기·저장, 선택, 형상 편집 | [개념](lessons/08-mesh-workshop/concepts.md) |
| 09 | 재질과 조명 | 재질, 광원, 노멀 맵, PBR | [개념](lessons/09-material-lighting/concepts.md) |
| 10 | 장면과 에셋 | 추가·복제·삭제, 그룹, 저장·복원 | [개념](lessons/10-assets-scenes/concepts.md) |
| 11 | 렌더링 효과 | 그림자, 반사, 투명도, HDR·블룸 | [개념](lessons/11-rendering-effects/concepts.md) |
| 12 | 애니메이션과 파티클 | 키프레임, 재생 제어, 파티클 | [개념](lessons/12-animation-particles/concepts.md) |
| 13 | 성능 실험 | CPU·GPU 측정, 인스턴싱, 컬링 | [개념](lessons/13-performance/concepts.md) |
| 14 | Qt 편집기 | 파일 메뉴, 속성, 조작 도구, 실행 취소 | [개념](lessons/14-qt-editor/concepts.md) |

**실행 코드: 00~02만 구현. 이후는 활동 계획이며, macOS 실행은 아직 미검증입니다.**

00~04 이후에는 선행 학습을 확인하고 관심 있는 활동을 선택합니다. 심화·확장은 선택 과정입니다.

[학습 방식](docs/learning-method.md) · [빌드·실행](docs/build.md) · [폴더 구조](docs/project-structure.md)
