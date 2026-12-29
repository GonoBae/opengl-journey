# 빌드와 실행

[전체 단계](../README.md)

## 준비

| 공통 | Windows | macOS |
| --- | --- | --- |
| VS Code, CMake 3.20 이상, Git | Visual Studio 2022 C++ 도구 | Xcode Command Line Tools |

`LESSON`에는 00~06 중 실행할 과정의 폴더 이름을 지정합니다.

01부터는 창과 컨텍스트를 만드는 GLFW를 사용합니다. 05와 06에서는 행렬 계산에 쓰는 GLM도 필요합니다. CMake가 첫 구성 때 필요한 라이브러리를 다운로드합니다.

아래는 02 예제입니다. 현재 카메라 실습을 실행하려면 각 명령의 `02-color-buffers`를 모두 `06-camera-input`으로 바꿉니다.

07부터는 구현 예정입니다. 00~06을 빌드할 때는 Qt가 필요하지 않습니다.

## Windows

```powershell
cmake -S . -B build/windows/02-color-buffers -G "Visual Studio 17 2022" -A x64 -DLESSON=02-color-buffers
cmake --build build/windows/02-color-buffers --config Debug
.\build\windows\02-color-buffers\Debug\opengl_journey.exe
```

## macOS

```bash
cmake -S . -B build/macos/02-color-buffers -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug -DLESSON=02-color-buffers
cmake --build build/macos/02-color-buffers
./build/macos/02-color-buffers/opengl_journey
```

## 기억할 것

- `-S`: 소스 위치 / `-B`: 빌드 위치 / `-DLESSON`: 학습 단계.
- 소스만 변경했다면 빌드와 실행을 반복합니다. 실행 중인 창은 먼저 닫습니다.
- Windows의 실행 파일과 CMake 캐시는 Mac에서 재사용하지 않습니다.
- VS Code에서 exe가 안 보이면 `files.exclude`에 `**/*.exe`가 있는지 확인합니다.
- C4819는 문자 인코딩 경고입니다. 현재 CMake는 MSVC에 UTF-8 옵션을 적용합니다.

## 검증 기록

- 2026-12-29 macOS에서 [06 카메라와 입력](../lessons/06-camera-input/README.md)의 자유 시점 빌드를 확인했습니다. 변경 후 실제 창 조작과 Windows 빌드는 미검증입니다.
- 2026-12-08 Windows/MSVC에서 00~02 빌드와 00 실행을 확인했습니다. 구조 변경 직후 01과 02의 GUI 동작은 재검증하지 않았습니다.
- macOS에서 [04 렌더러 구조](../lessons/04-renderer-structure/README.md)와 [05-01 물체 이동](../lessons/05-transforms-3d/README.md)의 빌드·실행을 확인했습니다. 두 예제의 Windows 빌드·실행은 미검증입니다.

이전 `build-verify`는 `build/_deps/glfw-src`를 참조하는 검증용 폴더입니다.
새 빌드 폴더의 독립 빌드를 확인하기 전에 기존 `build`를 통째로 삭제하지 않습니다.
이번 문서 정리에서는 빌드 폴더를 이동하거나 삭제하지 않았습니다.
