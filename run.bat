@echo off
title CVM++ Calculator
cls

echo.
echo  ==========================================
echo       CVM++ Stack-Based Virtual Machine
echo  ==========================================
echo.

SET CVM_EXE=%~dp0cvm.exe

:: Check cvm.exe exists
IF NOT EXIST "%CVM_EXE%" (
    echo  [ERROR] cvm.exe not found. Please build first.
    pause
    exit /b 1
)

:: Use provided script or default to calculator
IF "%~1"=="" (
    SET SCRIPT=%~dp0examples\calculator.cvm
) ELSE (
    SET SCRIPT=%~1
)

:: Check script exists
IF NOT EXIST "%SCRIPT%" (
    echo  [ERROR] Script not found: %SCRIPT%
    pause
    exit /b 1
)

echo  Running: %SCRIPT%
echo  ------------------------------------------
echo   Enter first number:
echo.
"%CVM_EXE%" "%SCRIPT%"
echo.
echo  ------------------------------------------
echo  Done!
echo.
pause
