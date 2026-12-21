@echo off
cd /d "%~dp0"
docker info >nul 2>&1
if errorlevel 1 (
 echo Start Docker Desktop and wait for the engine, then try again.
 pause
 exit /b 1
)
docker compose -f compose.yaml up -d
if errorlevel 1 goto failed
echo Waiting for the first simulated MQTT reading...
for /L %%i in (1,1,40) do (
 curl.exe --noproxy "*" --max-time 2 -fsS http://127.0.0.1:1880/reading 2>nul | findstr /C:"soil" >nul
 if not errorlevel 1 goto ready
 timeout /t 2 /nobreak >nul
)
docker compose -f compose.yaml logs --tail 25
:failed
echo SmartFarm could not start. Please share the error above.
pause
exit /b 1
:ready
echo SmartFarm is ready at http://127.0.0.1:1880/farm
start "" "http://127.0.0.1:1880/farm"
pause
