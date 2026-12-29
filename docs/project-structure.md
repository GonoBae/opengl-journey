# 프로젝트 구조

[전체 단계](../README.md)

| 위치 | 역할 |
| --- | --- |
| 루트 `CMakeLists.txt` | 공통 설정, 의존성 준비, LESSON 선택 |
| `lessons/<단계>/CMakeLists.txt` | 해당 단계 실행 타깃 정의 |
| `lessons/<단계>/src/main.cpp` | 단계별 실행 코드 |
| `lessons/<단계>/concepts.md` | 그림 중심 개념 설명 |
| `lessons/<단계>/notes/` | 날짜별 실습 기록과 개념 정리 |
| `lessons/<단계>/images/` | 개념도 SVG |
| `lessons/<단계>/README.md` | 실습 순서와 검증 기록 |
| `build/<운영체제>/<단계>/` | 권장 빌드 결과 위치. Git 제외 |

루트 CMake에서 `LESSON`으로 한 과정을 선택합니다. 실행 타깃 이름은 모두 `opengl_journey`입니다. 같은 과정의 활동은 하나의 프로그램에 순서대로 추가합니다. 예를 들어 05-01 물체 이동을 실행할 때는 `-DLESSON=05-transforms-3d`를 사용합니다.

- 00~02는 Hello World, 창 생성, 배경색 예제를 각각 보존합니다.
- 03은 `main.cpp`에서 셰이더를 준비하고 삼각형의 윤곽선을 그립니다.
- 04는 `Window`, `ShaderProgram`, `Mesh`, `Renderer`로 역할을 나눕니다.
- 05는 [모델 변환 순서](../lessons/05-transforms-3d/notes/2026-12-16-model-transforms.md)를 비교하고 큐브로 뷰·투영 행렬, 깊이 검사, 뒷면 제거를 실습합니다.
- 06은 `Window`에서 입력을 읽고 `main.cpp`에서 카메라의 위치·방향과 뷰 행렬을 계산합니다.

## 앞으로 나눌 책임

아래는 06 이후의 설계 계획입니다. 필요한 기능을 구현할 때 해당 과정의 `src/`에서 역할을 나눕니다.

| 영역 | 맡을 일 | 확인 방법 |
| --- | --- | --- |
| 엔진 · Camera | 위치, 방향, 관찰 중심, 뷰 행렬 계산 | 같은 이동량을 주면 GLFW와 Qt에서 같은 시점이 나온다 |
| 엔진 · Scene | 객체 ID, Transform, 계층, 메시 참조 관리 | 창을 열지 않고도 물체 두 개의 위치를 따로 바꿀 수 있다 |
| 엔진 · AssetManager | 에셋 ID로 메시·이미지를 찾고 공유 | 같은 모델을 두 번 배치하면 원본 하나를 참조한다 |
| 엔진 · Renderer | Scene과 Camera를 사용해 현재 렌더 타깃에 그리기 | 도킹 패널의 너비를 바꿔도 뷰포트 비율에 맞게 그린다 |
| 에디터 · Viewport | Qt 입력을 카메라 조작 또는 선택·편집 요청으로 변환 | 드래그 하나가 선택과 회전을 동시에 일으키지 않는다 |
| 에디터 · Outliner와 Details | 선택 ID 공유, 편집 명령 실행, 변경 이력 관리 | 숫자 입력과 기즈모가 같은 Transform을 바꾼다 |
| 에디터 · Content Browser | 프로젝트 에셋 검색·등록·배치 | 같은 에셋을 다시 배치하면 새 장면 객체가 생긴다 |

예를 들어 Details에서 X를 바꾸면 선택한 ID의 Transform을 수정하고 Viewport에 다시 그리기를 요청합니다. Renderer는 다음 프레임에 그 물체의 모델 행렬을 적용합니다. 패널마다 위치를 따로 저장하지 않습니다.

## 문서 그림

과정 개요 그림(`concept.svg`)은 `docs/diagrams/generate.py`로 생성합니다. Python 표준 라이브러리만 사용하며 프로젝트 빌드에는 필요하지 않습니다. 05 학습 노트의 실습 그림은 `images/`에 별도 SVG로 보관합니다.

이미지·메시·효과·움직임·성능 개념도는 `docs/diagrams/generate_workshops.py`로 생성합니다.
