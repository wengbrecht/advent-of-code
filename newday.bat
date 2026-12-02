@echo off
rem Usage: newday [YYDD]   example: 2603 = Dec 3, 2026. Asks if no code is given.
setlocal

set "CODE=%~1"
if not defined CODE set /p "CODE=Day to create (YYDD, e.g. 2603 for Dec 3, 2026): "

set "CODE" 2>nul | findstr /r /x "CODE=[0-9][0-9][0-9][0-9]" >nul
if errorlevel 1 goto bad_code
set "YEAR=20%CODE:~0,2%"
set "DD=%CODE:~2,2%"
if "%DD%" lss "01" goto bad_code
if "%DD%" gtr "25" goto bad_code
set "NAME=day%DD%"
set "DIR=%~dp0%YEAR%\%NAME%"

if exist "%DIR%\%NAME%.cpp" (
    echo %YEAR%\%NAME% already exists, nothing changed.
    if "%~1"=="" pause
    exit /b 1
)
if not exist "%DIR%" mkdir "%DIR%"
if not exist "%DIR%\%NAME%.txt" type nul > "%DIR%\%NAME%.txt"
if not exist "%DIR%\%NAME%_example.txt" type nul > "%DIR%\%NAME%_example.txt"

rem Write everything below the CPP marker into the new cpp file.
set "SELF=%~f0"
powershell -NoProfile -Command "$t = ((Get-Content -Raw $env:SELF) -split '(?m)^::CPP\r?\n')[1]; [IO.File]::WriteAllText((Join-Path $env:DIR ($env:NAME + '.cpp')), $t.Replace('DAYNAME', $env:NAME))"

echo Created %YEAR%\%NAME%
if "%~1"=="" pause
exit /b 0

:bad_code
echo Enter 4 digits: year then day 01-25, like 2603.
if "%~1"=="" pause
exit /b 1

::CPP
#include <fstream>
#include <iostream>
#include <string>

const std::string src = "DAYNAME.txt";

/*
    std::vector<std::string> lines;
    for (std::string line; std::getline(file, line);) {
        lines.push_back(line);
        std::cout << line << std::endl;
    }
*/

long part1(std::ifstream &file) {
    return 0;
}

long part2(std::ifstream &file) {
    return 0;
}

int main() {
    std::ifstream file(src);
    if (!file) {
        std::cerr << "Could not open " << src << "\n";
        return 1;
    }

    std::cout << part1(file) << std::endl;
    file.clear();
    file.seekg(0, std::ios::beg);
    std::cout << part2(file) << std::endl;

    return 0;
}
