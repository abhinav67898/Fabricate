@echo off
cd /d %~dp0..""

echo Compiling UI Sandbox..

g++ -I src sandbox/main.cpp src/UI/InventoryUI.cpp src/Textures/Textures.cpp -o UISandbox.exe -lraylib -lopengl32 -lgdi32 -lwinmm

if errorlevel 1 exit /b 1

UISandbox.exe