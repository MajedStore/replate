@echo off
rem Replate - creates demo data only when the data folder has no records.
rem Existing records are never changed. start.bat does not create data.
chcp 65001 >nul
cd /d "%~dp0"
if not exist data mkdir data

tasklist /fi "imagename eq replate.exe" 2>nul | find /i "replate.exe" >nul
if not errorlevel 1 (
    echo Replate sunucusu şu anda çalışıyor.
    echo Önce sunucu penceresini kapatın, sonra bu dosyayı tekrar çalıştırın.
    pause
    exit /b 1
)

if not exist backend\replate.exe (
    echo replate.exe bulunamadı, derleniyor...
    call build.bat
    if not exist backend\replate.exe (
        echo Derleme başarısız oldu. g++ kurulu mu?
        pause
        exit /b 1
    )
)

backend\replate.exe --demo-data
pause
