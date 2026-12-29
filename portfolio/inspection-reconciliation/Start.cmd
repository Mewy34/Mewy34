@echo off
cd /d "%~dp0"
if not exist ".venv\Scripts\python.exe" (
 python -m venv .venv
 if errorlevel 1 goto fail
)
set "P=.venv\Scripts\python.exe"
"%P%" -c "import pypdfium2,openpyxl,PIL,reportlab" 2>nul
if errorlevel 1 (
 "%P%" -m ensurepip --upgrade
 "%P%" -m pip install --only-binary=:all: pypdfium2 pillow openpyxl reportlab
 if errorlevel 1 goto fail
)
"%P%" omnex.py
if errorlevel 1 goto fail
exit /b
:fail
echo Setup or startup failed. Copy the error above for troubleshooting.
pause
