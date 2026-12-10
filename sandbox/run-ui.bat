@echo off
cd /d "%~dp0.."

echo Compiling UI Sandbox...

g++ -I src sandbox/main.cpp src/UI/InventoryUI.cpp src/UI/UI.cpp src/Textures/Textures.cpp src/Machines.cpp src/World.cpp src/Recipes/Recipes.cpp -o UISandbox.exe -lraylib -lopengl32 -lgdi32 -lwinmm

if errorlevel 1 exit /b 1

UISandbox.exe