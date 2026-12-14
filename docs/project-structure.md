# 프로젝트 구조

[전체 단계](../README.md)

| 위치 | 역할 |
| --- | --- |
| 루트 `CMakeLists.txt` | 공통 설정, 의존성 준비, LESSON 선택 |
| `lessons/<단계>/CMakeLists.txt` | 해당 단계 실행 타깃 정의 |
| `lessons/<단계>/src/main.cpp` | 단계별 실행 코드 |
| `lessons/<단계>/concepts.md` | 그림 중심 개념 설명 |
| `lessons/<단계>/images/` | 개념도 SVG |
| `lessons/<단계>/README.md` | 실습 순서와 검증 기록 |
| `build/<운영체제>/<단계>/` | 권장 빌드 결과 위치. Git 제외 |

루트 CMake에서 `LESSON`으로 한 과정을 선택합니다. 실행 타깃 이름은 모두 `opengl_journey`입니다. 같은 과정의 활동은 하나의 프로그램에 순서대로 추가합니다. 예를 들어 05-01 물체 이동을 실행할 때는 `-DLESSON=05-transforms-3d`를 사용합니다.

- 00~02는 Hello World, 창 생성, 배경색 예제를 각각 보존합니다.
- 03은 `main.cpp`에서 셰이더를 준비하고 삼각형의 윤곽선을 그립니다.
- 04는 `Window`, `ShaderProgram`, `Mesh`, `Renderer`로 역할을 나눕니다.
- 05는 모델 행렬로 삼각형을 이동합니다. 05-02 물체 회전부터는 예정된 활동입니다.

개념도는 `docs/diagrams/generate.py`로 생성합니다. Python 표준 라이브러리만 사용하며 프로젝트 빌드에는 필요하지 않습니다.

이미지·메시·효과·움직임·성능 개념도는 `docs/diagrams/generate_workshops.py`로 생성합니다.
