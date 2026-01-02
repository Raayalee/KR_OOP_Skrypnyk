@echo off
setlocal enabledelayedexpansion

echo ==========================================
echo    TacTickle Game - Build and Run
echo ==========================================
echo.

REM Get script directory (where this bat file is located)
set "SCRIPT_DIR=%~dp0"
set "SCRIPT_DIR=%SCRIPT_DIR:~0,-1%"

echo [INFO] Project directory: %SCRIPT_DIR%
echo.

REM Check Python
where python >nul 2>nul
if !ERRORLEVEL! NEQ 0 (
    echo [ERROR] Python not found!
    echo Install Python 3.7+ from python.org
    pause
    exit /b 1
)
echo [OK] Python found
echo.

REM ==========================================
echo [STEP 1] Building backend C++
echo ==========================================
echo.

set "BACKEND_DIR=%SCRIPT_DIR%\backend_cpp"

if not exist "%BACKEND_DIR%" (
    echo [ERROR] Cannot find backend_cpp directory!
    echo Expected: %BACKEND_DIR%
    pause
    exit /b 1
)

cd /d "%BACKEND_DIR%"
echo [INFO] Working in: %CD%
echo.

set "BUILD_SUCCESS=0"

REM Try CMake first
where cmake >nul 2>nul
if !ERRORLEVEL! EQU 0 (
    echo [INFO] CMake found, trying CMake build...
    
    if not exist "%BACKEND_DIR%\build" mkdir "%BACKEND_DIR%\build"
    cd /d "%BACKEND_DIR%\build"
    
    echo [INFO] Running cmake...
    cmake "%BACKEND_DIR%" -DCMAKE_BUILD_TYPE=Debug
    
    if !ERRORLEVEL! EQU 0 (
        echo [INFO] Building with cmake...
        cmake --build . --config Debug
        
        if !ERRORLEVEL! EQU 0 (
            echo [OK] CMake build successful!
            set "BUILD_SUCCESS=1"
        ) else (
            echo [WARNING] CMake build failed
        )
    ) else (
        echo [WARNING] CMake configure failed
    )
    
    cd /d "%BACKEND_DIR%"
)

REM Try g++ if CMake failed
if !BUILD_SUCCESS! EQU 0 (
    where g++ >nul 2>nul
    if !ERRORLEVEL! EQU 0 (
        echo [INFO] Trying g++ compiler...
        
        if not exist "%BACKEND_DIR%\bin" mkdir "%BACKEND_DIR%\bin"
        
        g++ -std=c++17 -I"%BACKEND_DIR%\include" "%BACKEND_DIR%\src\Board.cpp" "%BACKEND_DIR%\src\GameState.cpp" "%BACKEND_DIR%\src\WinChecker.cpp" "%BACKEND_DIR%\src\MoveValidator.cpp" "%BACKEND_DIR%\src\GameEngine.cpp" "%BACKEND_DIR%\src\CommandProcessor.cpp" "%BACKEND_DIR%\src\AIPlayer.cpp" "%BACKEND_DIR%\src\main.cpp" -o "%BACKEND_DIR%\bin\backend.exe"
        
        if !ERRORLEVEL! EQU 0 (
            echo [OK] g++ build successful!
            set "BUILD_SUCCESS=1"
        ) else (
            echo [WARNING] g++ build failed
        )
    )
)

REM Try Visual Studio cl.exe if previous methods failed
if !BUILD_SUCCESS! EQU 0 (
    echo [INFO] Looking for Visual Studio...
    
    set "VSWHERE=C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe"
    if exist "!VSWHERE!" (
        for /f "usebackq tokens=*" %%i in (`"!VSWHERE!" -latest -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
            set "VS_PATH=%%i"
        )
        
        if defined VS_PATH (
            set "VCVARS=!VS_PATH!\VC\Auxiliary\Build\vcvars64.bat"
            if exist "!VCVARS!" (
                echo [INFO] Found Visual Studio at: !VS_PATH!
                echo [INFO] Initializing MSVC environment...
                
                call "!VCVARS!" >nul 2>nul
                
                if not exist "%BACKEND_DIR%\bin" mkdir "%BACKEND_DIR%\bin"
                
                echo [INFO] Compiling with MSVC cl.exe...
                cl /nologo /EHsc /std:c++17 /I"%BACKEND_DIR%\include" /Fe:"%BACKEND_DIR%\bin\backend.exe" "%BACKEND_DIR%\src\Board.cpp" "%BACKEND_DIR%\src\GameState.cpp" "%BACKEND_DIR%\src\WinChecker.cpp" "%BACKEND_DIR%\src\MoveValidator.cpp" "%BACKEND_DIR%\src\GameEngine.cpp" "%BACKEND_DIR%\src\CommandProcessor.cpp" "%BACKEND_DIR%\src\AIPlayer.cpp" "%BACKEND_DIR%\src\main.cpp"
                
                if !ERRORLEVEL! EQU 0 (
                    echo [OK] MSVC build successful!
                    set "BUILD_SUCCESS=1"
                    
                    REM Clean up .obj files
                    del /q *.obj 2>nul
                ) else (
                    echo [WARNING] MSVC build failed
                )
            )
        )
    )
)

REM Check if build was successful
if !BUILD_SUCCESS! EQU 0 (
    echo.
    echo [ERROR] Failed to build backend!
    echo.
    echo Please install one of:
    echo   1. CMake from cmake.org
    echo   2. MinGW-w64 with g++
    echo   3. Visual Studio with C++ tools
    echo.
    pause
    exit /b 1
)

REM Find backend.exe
set "BACKEND_EXE="
if exist "%BACKEND_DIR%\build\Debug\backend.exe" set "BACKEND_EXE=%BACKEND_DIR%\build\Debug\backend.exe"
if exist "%BACKEND_DIR%\build\backend.exe" set "BACKEND_EXE=%BACKEND_DIR%\build\backend.exe"
if exist "%BACKEND_DIR%\bin\backend.exe" set "BACKEND_EXE=%BACKEND_DIR%\bin\backend.exe"

if "!BACKEND_EXE!"=="" (
    echo [ERROR] backend.exe not found after build!
    pause
    exit /b 1
)

echo.
echo [OK] Backend location: !BACKEND_EXE!
echo.

REM ==========================================
echo [STEP 2] Running tests
echo ==========================================
echo.

"!BACKEND_EXE!" --run-tests

if !ERRORLEVEL! NEQ 0 (
    echo [WARNING] Some tests may have failed
)

echo.

REM ==========================================
echo [STEP 3] Starting game
echo ==========================================
echo.

set "FRONTEND_DIR=%SCRIPT_DIR%\frontend_python"

if not exist "%FRONTEND_DIR%\main.py" (
    echo [ERROR] Cannot find frontend_python/main.py!
    pause
    exit /b 1
)

cd /d "%FRONTEND_DIR%"
echo [INFO] Starting GUI from: %CD%
echo.

REM Try py launcher first (more reliable on Windows), then python
where py >nul 2>nul
if !ERRORLEVEL! EQU 0 (
    py -3 main.py
) else (
    python main.py
)

if !ERRORLEVEL! NEQ 0 (
    echo.
    echo [ERROR] Game exited with error!
    echo.
    echo If tkinter is missing, reinstall Python with "tcl/tk and IDLE" option
    pause
)

cd /d "%SCRIPT_DIR%"
endlocal
