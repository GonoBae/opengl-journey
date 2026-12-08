# 00. 개발 환경과 CMake

[전체 단계](../../README.md) · [실습 안내](README.md)

![구성 → 컴파일 → 링크를 설명하는 개념도](images/concept.svg)

**CMake는 빌드를 준비하고, 컴파일러·링커가 실행 파일을 만듭니다.**

| 설정 | 의미 |
| --- | --- |
| `-B 경로` | 빌드 파일을 저장할 위치 |
| `-DLESSON=...` | 빌드할 학습 단계 선택 |
| `add_subdirectory(...)` | 하위 폴더의 CMakeLists.txt 처리 |

`CACHE STRING`은 문자열 설정을 기억하고, `PROPERTY STRINGS`는 선택 후보를 표시합니다. 후보 등록만으로 입력을 제한하지는 않습니다.

[빌드 명령과 준비 도구](../../docs/build.md)
