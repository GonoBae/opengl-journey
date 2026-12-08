# 02. 색상과 버퍼

[전체 단계](../../README.md) · [실습 안내](README.md)

![색 설정 · 버퍼 교환를 설명하는 개념도](images/concept.svg)

**색을 정하기 → 뒤쪽 버퍼 채우기 → 완성 화면 표시하기.**

```cpp
glClearColor(1.f, 0.f, 0.f, 1.f); // RGBA: 빨강
glClear(GL_COLOR_BUFFER_BIT);   // 현재 대상의 색상 버퍼 지우기
glfwSwapBuffers(window);        // 표시 전환
```

현재 기본 설정에서 그리기 대상은 뒤쪽 버퍼입니다. `glClear`가 항상 뒤쪽 버퍼에만 작동하는 것은 아닙니다.
연속 애니메이션은 `glfwPollEvents`와 시간 측정을 도입하는 다음 실습입니다.
