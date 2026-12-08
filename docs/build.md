# 빌드와 실행

[전체 단계](../README.md)

## 준비

| 공통 | Windows | macOS |
| --- | --- | --- |
| VS Code, CMake 3.20 이상, Git | Visual Studio 2022 C++ 도구 | Xcode Command Line Tools |

처음 구성할 때 GLFW를 다운로드합니다. `LESSON`은 00~02 중 하나를 선택합니다.
아래는 02 예제입니다. 단계별로 `LESSON`과 빌드 폴더 이름을 함께 바꾸면 됩니다.

## Windows

```powershell
cmake -S . -B build/windows/02-color-buffers -G "Visual Studio 17 2022" -A x64 -DLESSON=02-color-buffers
cmake --build build/windows/02-color-buffers --config Debug
.\build\windows\02-color-buffers\Debug\opengl_journey.exe
```

## macOS

macOS 명령은 안내용이며 실제 기기 검증 전입니다.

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

2026-12-08: Windows/MSVC에서 00~02 빌드 성공, 00 실행 확인.
01~02의 GUI 동작은 구조 변경 직후 재검증하지 않았습니다.
이전 `build-verify`는 `build/_deps/glfw-src`를 참조하는 검증용 폴더입니다.
새 빌드 폴더의 독립 빌드를 확인하기 전에 기존 `build`를 통째로 삭제하지 않습니다.
이번 문서 정리에서는 빌드 폴더를 이동하거나 삭제하지 않았습니다.
