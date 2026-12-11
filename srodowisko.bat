@echo off
rem Jezeli ponizej brakuje wersji narzedzia, usun "rem" przed jego linia i wpisz wlasna sciezke.
rem set "PATH=C:\MinGW\bin;%PATH%"
rem set "PATH=C:\Python313;%PATH%"
rem set "PATH=C:\Program Files\Git\cmd;%PATH%"
cd /d "%~dp0"
g++ --version | findstr g++
cppcheck --version
python --version
python -m gcovr --version | findstr gcovr
git --version
cmd /k
