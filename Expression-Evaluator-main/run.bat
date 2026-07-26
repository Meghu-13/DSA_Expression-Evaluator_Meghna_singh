5+5@echo off

rem Move to the folder where this script is saved, just in case you run it from somewhere else
cd /d "%~dp0"

echo Compiling the Expression Evaluator...

rem g++ is the C++ compiler
rem -I./include tells it where to find the header files (.h)
rem src/*.cpp tells it to compile all the C++ files in the src folder together
rem -o evaluator.exe tells it to name the final program "evaluator.exe"
g++ -I./include src/*.cpp -o evaluator.exe

rem Check if there were any compiler errors (if errorlevel is not 0, it means it failed)
if %errorlevel% neq 0 (
    echo.
    echo Compilation Failed! Please check the errors above.
    pause
    exit /b %errorlevel%
)

echo Compilation Successful! Running the program...
echo.

rem Run the newly created program
evaluator.exe

rem Pause at the end so the window doesn't close immediately if you double-clicked it
pause
