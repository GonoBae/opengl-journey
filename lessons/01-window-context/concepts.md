# 01. 창과 컨텍스트

[전체 단계](../../README.md) · [실습 안내](README.md)

![창과 실행 환경를 설명하는 개념도](images/concept.svg)

**컨텍스트를 만든 뒤, 현재 스레드에서 사용할 컨텍스트로 선택합니다.**

| 함수 | 역할 |
| --- | --- |
| `glfwCreateWindow` | 창과 컨텍스트 생성 |
| `glfwMakeContextCurrent` | 현재 스레드가 사용할 컨텍스트 선택 |
| `glfwWaitEvents` | 이벤트가 올 때까지 기다린 뒤 처리 |
| `glfwDestroyWindow / glfwTerminate` | 창 정리 / GLFW 전체 정리 |

`glfwCreateWindow(너비, 높이, 제목, 모니터, 공유할 창)` — 마지막 둘이 `nullptr`이면 일반 창, 자원 공유 없음.
창 크기는 화면 좌표 단위이며 실제 픽셀 수와 다를 수 있습니다.
