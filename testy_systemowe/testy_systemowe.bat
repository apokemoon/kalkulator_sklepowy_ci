@echo off
rem Testy systemowe kalkulatora sklepowego (UC-1 - UC-6).
rem Dane wejsciowe: tc_n.txt, wynik programu: wynik\tc_n.txt.
rem Kod wyjscia = liczba niezaliczonych testow (0 = wszystkie zaliczone).
setlocal
cd /d "%~dp0"
set PROGRAM=..\kalkulator_sklepowy.exe
set NIEZALICZONE=0
if not exist wynik mkdir wynik

call :test TC-1 tc_1.txt "Wynik: 19,80 zl"
call :test TC-2 tc_2.txt "Nie mozna dzielic przez zero."
call :test TC-3 tc_3.txt "Po obnizce:       72,00 zl"
call :test TC-4 tc_4.txt "Razem:    1 728,49 zl"
call :test TC-5 tc_5.txt "Cena brutto: 12,30 zl"
call :test TC-6 tc_6.txt "Cena brutto: 1,04 zl"
call :test TC-7 tc_7.txt "Nieznana opcja."

echo Niezaliczone testy: %NIEZALICZONE%
exit /b %NIEZALICZONE%

:test
"%PROGRAM%" < %2 > wynik\%2
findstr /c:%3 wynik\%2 > nul
if errorlevel 1 (
    echo %1 NIEZALICZONY: w wynik\%2 brak tekstu %3
    set /a NIEZALICZONE+=1
) else (
    echo %1 ZALICZONY
)
exit /b 0
