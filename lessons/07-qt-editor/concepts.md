# 07. Qt 에디터

[전체 단계](../../README.md) · [활동 목록과 완료 기준](README.md)

> 목표 화면입니다. 물체 선택과 속성 편집은 08에서 구현할 예정입니다.

![왼쪽 Outliner와 중앙 OpenGL Viewport, 오른쪽 Details가 같은 장면을 표시하는 목표 화면](images/concept.svg)

**Qt는 창과 입력을 관리하고, 엔진은 카메라를 계산하고 장면을 그립니다.**

`QMainWindow` 중앙에 `QOpenGLWidget`을 두고 양옆에 이동할 수 있는 `QDockWidget`을 배치합니다.

| 06에서 직접 하던 일 | Qt 뷰포트에서 할 일 |
| --- | --- |
| 창 생성 후 GPU 자원 준비 | `initializeGL()`에서 현재 컨텍스트로 초기화 |
| 프레임버퍼 크기에 맞춰 화면 비율 계산 | `resizeGL()`에서 뷰포트 크기 변경에 대응 |
| 반복문에서 매 프레임 그리기 | 입력이나 장면이 바뀌면 `update()`로 요청하고 `paintGL()`에서 그리기 |
| GLFW로 키와 마우스 조회 | Qt 이벤트로 카메라에 전달할 입력 상태 갱신 |

Qt의 이벤트 루프가 화면 갱신과 표시를 관리합니다. 위젯이 사용하는 기본 프레임버퍼는 `defaultFramebufferObject()`로 확인하고 GPU 자원은 해당 컨텍스트가 현재 상태일 때 정리합니다.
