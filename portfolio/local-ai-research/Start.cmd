@echo off
cd /d "%~dp0"
curl.exe -fsS http://127.0.0.1:48761/models >nul 2>nul
if not errorlevel 1 goto open
start "Macay Research Desk" /min node.exe server.cjs
timeout /t 2 /nobreak >nul
:open
start "" http://127.0.0.1:48761/
