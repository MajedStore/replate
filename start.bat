@echo off
rem Replate - starts the C++ server and opens the web interface.
chcp 65001 >nul
cd /d "%~dp0"
if not exist data mkdir data

if not exist backend\replate.exe (
    echo replate.exe bulunamadı, derleniyor...
    call build.bat
    if not exist backend\replate.exe (
        echo Derleme başarısız oldu. g++ kurulu mu?
        pause
        exit /b 1
    )
)

echo Replate başlatılıyor: http://127.0.0.1:8080
echo Sunucuyu durdurmak için bu pencereyi kapatın veya Ctrl+C tuşlarına basın.
start "" http://127.0.0.1:8080
backend\replate.exe 8080
pause
