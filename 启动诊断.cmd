@echo off
setlocal
chcp 65001 >nul
title FourFriends 2.2 - Startup check
pushd "%~dp0"
if errorlevel 1 goto patherror
echo 四小只 2.2   启动诊断
echo.
if not exist ".\四小只.exe" goto missing
echo 正在启动。桌宠运行时，这个窗口会等待。
echo 如果已看到角色，请右键角色选择退出，再查看退出码。
echo 如果仍看不到角色，请记下退出码和错误提示以便排查。
echo.
".\四小只.exe"
set "ret=%errorlevel%"
echo.
echo 程序退出码  %ret%
if "%ret%"=="0" echo 程序正常退出，或已通知正在运行的桌宠回到右下角。
if not "%ret%"=="0" echo 请保留这行退出码和系统弹出的提示。
goto done
:missing
echo 找不到 四小只.exe。请完整解压，并保留原来的文件名。
set "ret=2"
goto done
:patherror
echo 无法打开所在目录。请解压到可以正常打开的文件夹。
pause
exit /b 3
:done
popd
pause
exit /b %ret%
