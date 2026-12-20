# Reminder94 (ComphyCat Reminder, C++)

## 개요

- 개발 기간: 2025 (06/28 ~ 06/30, 08/27 ~ 09/08), 2026 (4/26, 12/13 ~)

- 개발자: 서정욱

- 프로젝트 종류: Windows 데스크톱 응용 프로그램

- 언어 및 컴파일러: C++23, MSYS2 mingw64 g++ 15.2.0

- 개발 환경: Visual Studio Code

- [Reminder20](https://github.com/471suhj/Reminder20)과 같은 역할의 응용 프로그램을 C++로 작성하고자 넓은 시간 간격을 두고 작업하고 있습니다.

- 현재 기존 코드에서 신규 작성 코드로 기능을 이전하는 과정에 있습니다.
  
  재작성 후 제거 예정인 mainwin.cpp, msgwin.cpp, state-check.cpp, 그리고 수정 예정인 main.cpp, settings.cpp의 경우 신규 코드와 정리 상태 및 convention이 다를 수 있습니다.

## 구성 요소 설치 및 실행

1. [Visual Studio Code를 설치](https://code.visualstudio.com/download)합니다.

2. Visual Studio Code의 Extensions(Ctrl+Shift+X)에서 C/C++ Extension Pack을 설치합니다.

3. MSYS2를 설치하고, 그중 MinGW64를 설치합니다.

    - [설치 프로그램을 다운로드](https://www.msys2.org/#installation)받은 후 실행하여 설치를 진행합니다. 구성 요소 설치 폴더를 기본값에서 변경할 경우 Path, launch.json, tasks.json, settings.json의 수정이 필요합니다.

    - 설치 마지막 단계에서 Run MSYS2 now.를 선택하고 종료합니다. (또는 시작 메뉴에서 설치된 'MSYS2' 폴더의 'MSYS2 MSYS' 터미널을 실행합니다.)

    - MinGW64를 설치합니다.

        ```
        pacman -S mingw-w64-x86_64-toolchain
        ```

    - 설치가 완료된 후 PATH에 설치된 폴더를 추가하면 사용하기 편리합니다.

        시작 메뉴에서 'Edit environment variables for your account' (계정의 환경 변수 편집)를 검색하여 실행한 후, 사용자 변수 중 Path에 MinGW64 폴더 위치를 추가합니다.

        일반적으로 폴더 위치는 `C:\msys64\mingw64\bin\`입니다.

4. [git을 설치](https://git-scm.com/install/windows)한 후 레포지토리를 clone합니다.

    ```
    cd (레포지토리를 저장할 위치)
    
    git clone https://github.com/471suhj/Reminder94
    
    cd Reminder94
    ```

5. Visual Studio Code에서 레포지토리를 엽니다. Trusted Workspace로 등록되었는지 확인하시기 바랍니다.

    ```
    code .
    ```

6. Visual Studio Code에서 F5 또는 Run>Start Debugging으로 debug를 시작합니다.