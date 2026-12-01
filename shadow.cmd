@echo off
rem shadow: the project CLI (shadow.py). Python 3.9 or newer.
where py >nul 2>nul
if %errorlevel%==0 (
    py -3 "%~dp0shadow.py" %*
) else (
    python "%~dp0shadow.py" %*
)
exit /b %errorlevel%
