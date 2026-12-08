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

00~02는 각각 Hello World, 창 생성, 배경색 예제입니다.
루트에서 한 단계만 선택하므로 각 단계의 실행 타깃 이름은 동일하게 `opengl_journey`입니다.
03 이후는 개념과 활동 계획만 있으며, 아직 실행 타깃이 없습니다.
과정 번호와 폴더 번호는 대표 README의 순서와 같습니다. 선택·심화 활동의 선행 조건은 각 과정 README에서 확인합니다.
활동을 독립 실행 예제로 구현할 때 `lessons/<번호-주제>/src`를 추가하고 LESSON 선택 목록에 등록합니다. 기존 레슨은 학습 스냅샷으로 보존합니다.

00~03은 작은 main.cpp로 실행 흐름을 익힙니다.
04부터 실제 반복과 수명 관리의 필요에 따라 Window, ShaderProgram, Renderer 등을 분리합니다.

개념도는 `docs/diagrams/generate.py`로 생성합니다. Python 표준 라이브러리만 사용하며 프로젝트 빌드에는 필요하지 않습니다.

이미지·메시·효과·움직임·성능 개념도는 `docs/diagrams/generate_workshops.py`로 생성합니다.
