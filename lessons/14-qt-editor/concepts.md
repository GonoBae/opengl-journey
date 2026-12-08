# 14. Qt 에디터

[전체 단계](../../README.md) · [활동 목록과 완료 기준](README.md)

> 예정 단계의 개념도입니다. 아직 구현하지 않았습니다.

![UI와 렌더링를 설명하는 개념도](images/concept.svg)

**Qt가 창과 이벤트를 관리하고, 렌더러는 그리기를 담당합니다.**

| QOpenGLWidget | 역할 |
| --- | --- |
| `initializeGL` | GPU 자원 초기화 |
| `resizeGL` | 크기 변경 대응 |
| `paintGL` | 요청된 화면 그리기 |

위젯은 내부 FBO를 사용합니다. 그리기 대상을 무조건 0으로 가정하지 말고 `defaultFramebufferObject()`를 확인합니다.
