@echo off
setlocal
chcp 1251 >nul
set "src=%~f1"
if "%~1"=="" set "src=%~dp0..\ZDN-2026\Project1"
if not exist "%src%\Parm.cpp" exit /b 2
for /d %%D in ("%ProgramFiles%\Microsoft Visual Studio\2022\*") do if exist "%%D\VC\Auxiliary\Build\vcvars32.bat" call "%%D\VC\Auxiliary\Build\vcvars32.bat"
set "work=%TEMP%\zdn-module-%RANDOM%-%RANDOM%"
mkdir "%work%" || exit /b 2
pushd "%work%"
cl /source-charset:.1251 /execution-charset:.1251 /nologo /EHsc /std:c++17 /I"%src%" "%~dp0diagnostics.cpp" "%src%\Error.cpp" "%src%\PolishNotation.cpp" /Fe:checks.exe || exit /b 2
checks.exe
set "rc=%errorlevel%"
popd
if "%rc%"=="0" echo PASS 2/2
if "%~1"=="" pause
exit /b %rc%
