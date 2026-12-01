@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
cd /d C:\github\stm32-yangin-alarm
if not exist build mkdir build
cl /nologo /W4 /std:c11 /I firmware\App /I firmware\Core\Inc tests\test_fire_alarm.c firmware\App\fire_alarm.c /Fe:build\test_fire_alarm.exe
if errorlevel 1 exit /b 1
build\test_fire_alarm.exe
if errorlevel 1 exit /b 1
cl /nologo /W4 /std:c11 /I firmware\App /I firmware\Core\Inc sim\sim_main.c firmware\Core\Src\app.c firmware\App\fire_alarm.c /Fe:build\sim.exe
if errorlevel 1 exit /b 1
build\sim.exe
