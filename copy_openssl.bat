@echo off
REM Copies OpenSSL DLLs next to your .exe so Qt SSL (HTTPS) works.
REM Arg1 = Qt bin dir (e.g. from QT_INSTALL_BINS), Arg2 = build output dir (where .exe is)
set "QT_BIN=%~1"
set "DEST=%~2"
if not exist "%DEST%" exit /b 0

set "OPENSSL_BIN="
if exist "%QT_BIN%\libssl-1_1-x64.dll" set "OPENSSL_BIN=%QT_BIN%"
if exist "%QT_BIN%\libeay32.dll" set "OPENSSL_BIN=%QT_BIN%"
if not defined OPENSSL_BIN (
  for %%A in ("%QT_BIN%\..\..\Tools\OpenSSL_Win64\bin") do if exist "%%~A\libssl-1_1-x64.dll" set "OPENSSL_BIN=%%~A"
)
if not defined OPENSSL_BIN (
  for %%A in ("%QT_BIN%\..\..\Tools\OpenSSL\Win_x64\bin") do if exist "%%~A\libssl-1_1-x64.dll" set "OPENSSL_BIN=%%~A"
)
if not defined OPENSSL_BIN exit /b 0

copy /Y "%OPENSSL_BIN%\libssl-1_1-x64.dll" "%DEST%\" 2>nul
copy /Y "%OPENSSL_BIN%\libcrypto-1_1-x64.dll" "%DEST%\" 2>nul
if exist "%OPENSSL_BIN%\libeay32.dll" (
  copy /Y "%OPENSSL_BIN%\libeay32.dll" "%DEST%\" 2>nul
  copy /Y "%OPENSSL_BIN%\ssleay32.dll" "%DEST%\" 2>nul
)
exit /b 0
