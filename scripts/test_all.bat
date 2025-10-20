@echo off
setlocal enabledelayedexpansion

REM 切到项目根（脚本所在目录的上一级），支持路径中有空格
pushd "%~dp0\.." || (
  echo 无法切换到项目根目录: "%~dp0\.."
  exit /b 1
)
set "PROJECT_ROOT=%CD%"

REM 确保 scripts 目录存在，并设置日志与临时输入路径
if not exist "%PROJECT_ROOT%\scripts" mkdir "%PROJECT_ROOT%\scripts" 2>nul
set "SCRIPT_DIR=%PROJECT_ROOT%\scripts"
set "LOG=%SCRIPT_DIR%\test_all.log"
set "TMP=%TEMP%\atm_test_input.txt"

REM 立即创建并初始化日志（确保文件存在）
>"%LOG%" (
  echo === ATM automated test log ===
  echo Project root: %PROJECT_ROOT%
  echo Start: %DATE% %TIME%
  echo.
)
echo 日志初始化：%LOG%
echo.

REM 构建阶段说明（在控制台与日志）
>> "%LOG%" echo 正在构建或检查可执行文件...
echo 正在构建或检查可执行文件...

set "TARGET=%PROJECT_ROOT%\build\atm.exe"

REM 如果已存在可执行文件，记录并继续
if exist "%TARGET%" (
  echo 找到可执行文件：%TARGET% >> "%LOG%"
  echo 找到可执行文件：%TARGET%
) else (
  if exist "%PROJECT_ROOT%\Makefile" (
    echo 使用 Makefile 构建，实时输出已启用... >> "%LOG%"
    echo 使用 Makefile 构建，实时输出已启用...
    REM 使用 PowerShell Tee-Object 实时写日志并回显
    powershell -Command "& { cmd /c 'make' } 2>&1 | Tee-Object -FilePath '%LOG%' -Append"
    if errorlevel 1 (
      echo Make 构建失败，详见 %LOG%
      type "%LOG%"
      popd
      exit /b 1
    )
  ) else (
    echo Makefile 未找到，使用 g++ 构建... >> "%LOG%"
    echo Makefile 未找到，使用 g++ 构建...
    if not exist "%PROJECT_ROOT%\build" mkdir "%PROJECT_ROOT%\build" 2>nul
    powershell -Command "& { cmd /c 'g++ -std=c++11 -Wall -Wextra \"%PROJECT_ROOT%\\src\\*.cpp\" -o \"%TARGET%\"' } 2>&1 | Tee-Object -FilePath '%LOG%' -Append"
    if errorlevel 1 (
      echo g++ 构建失败，详见 %LOG%
      type "%LOG%"
      popd
      exit /b 1
    )
  )
)

if not exist "%TARGET%" (
  echo ERROR: build\atm.exe 未找到，构建失败。 >> "%LOG%"
  echo 构建失败，找不到可执行文件。请检查编译输出。
  type "%LOG%"
  popd
  exit /b 1
)

REM 读取数据文件并准备测试输入（保留原逻辑）
set "DATA_FILE=%PROJECT_ROOT%\data\userinfo.txt"
if not exist "%DATA_FILE%" (
  echo ERROR: 数据文件 %DATA_FILE% 未找到。 >> "%LOG%"
  echo 数据文件缺失：%DATA_FILE%。请创建后重试。
  type "%LOG%"
  popd
  exit /b 1
)

for /f "usebackq tokens=1-7 delims= " %%A in ("%DATA_FILE%") do (
  set "IDX=%%A"
  set "ACC=%%B"
  set "NAME=%%C"
  set "ID=%%D"
  set "PSW=%%E"
  set "BAL=%%F"
  set "DAILY=%%G"
  goto got_first
)
:got_first

if "%ACC%"=="" (
  echo ERROR: 数据文件 %DATA_FILE% 内容不合法（找不到第一条记录）。 >> "%LOG%"
  echo 数据文件内容不合法，请检查。
  type "%LOG%"
  popd
  exit /b 1
)

set "DEST_ACC="
for /f "usebackq skip=1 tokens=2 delims= " %%X in ("%DATA_FILE%") do (
  set "DEST_ACC=%%X"
  goto got_dest
)
:got_dest
if "%DEST_ACC%"=="" (
  set "DEST_ACC=%ACC%"
  echo 未找到第二条记录，转账目标将使用测试账号自身（用于测试失败分支） >> "%LOG%"
  echo 未找到第二条记录，目标设为自身：%DEST_ACC%
) else (
  echo 使用第二条记录作为转账目标：%DEST_ACC% >> "%LOG%"
  echo 使用第二条记录作为转账目标：%DEST_ACC%
)

>> "%LOG%" echo 使用测试账号: %ACC% (用户: %NAME%, idx: %IDX%)
>> "%LOG%" echo.

REM 生成交互输入（按原计划）
(
  echo %ACC%
  echo 000000
  echo %PSW%
  echo 1
  echo 2
  echo 50
  echo 100
  echo 3
  echo %DEST_ACC%
  echo %DEST_ACC%
  echo 100
  echo 4
  echo 123456
  echo 123456
  echo 0
  echo 5
) > "%TMP%"

>> "%LOG%" echo === PLANNED INPUTS (按程序接受顺序) ===
>> "%LOG%" echo 1) 输入账号（测试账号）: %ACC%
>> "%LOG%" echo 2) 错误密码尝试: 000000
>> "%LOG%" echo 3) 正确密码: %PSW%
>> "%LOG%" echo 4) 主菜单选择: 1 (查询余额)
>> "%LOG%" echo 5) 主菜单选择: 2 (取款)
>> "%LOG%" echo    - 首次取款输入: 50 (期望被拒)
>> "%LOG%" echo    - 再次取款输入: 100 (期望成功或按程序逻辑处理)
>> "%LOG%" echo 6) 主菜单选择: 3 (转账)
>> "%LOG%" echo    - 转账目标第一次输入: %DEST_ACC%
>> "%LOG%" echo    - 转账目标确认输入: %DEST_ACC%
>> "%LOG%" echo    - 转账金额: 100
>> "%LOG%" echo 7) 主菜单选择: 4 (修改密码)
>> "%LOG%" echo    - 新密码1: 123456
>> "%LOG%" echo    - 新密码2: 123456
>> "%LOG%" echo 8) 主菜单选择: 0 返回
>> "%LOG%" echo 9) 主菜单选择: 5 退出程序
>> "%LOG%" echo.

echo 已生成测试输入文件：%TMP%
echo 计划的每一步（含中文说明）已写入日志，接下来运行程序并捕获全部输出...
echo.

>> "%LOG%" echo === PROGRAM OUTPUT (开始运行程序) ===
>> "%LOG%" echo Running: "%TARGET%" < "%TMP%"
>> "%LOG%" echo.

REM 使用 PowerShell Tee-Object 运行可执行并实时记录输出（包含 stderr）
powershell -Command "& { cmd /c '\"%TARGET%\" < \"%TMP%\"' } 2>&1 | Tee-Object -FilePath '%LOG%' -Append"
set "RC=%ERRORLEVEL%"

>> "%LOG%" echo.
>> "%LOG%" echo === PROGRAM RUN FINISHED ===
>> "%LOG%" echo ExitCode: %RC%
>> "%LOG%" echo End: %DATE% %TIME%
>> "%LOG%" echo === End of log ===

echo.
echo ==== 测试完成，开始显示完整日志（包含计划的输入与程序输出） ====
echo.
type "%LOG%"

if not "%RC%"=="0" (
  echo.
  echo 程序以退出码 %RC% 结束。请查看上方日志确定失败点。
  echo See log: %LOG%
)

REM 清理临时输入文件（保留日志）
if exist "%TMP%" del /f /q "%TMP%"

popd
endlocal

exit /b %RC%
