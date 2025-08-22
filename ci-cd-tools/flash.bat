@echo off
REM usage: flash [{Debug|Release}] [serial-number]
REM {} means choose one option. [] optional arg
REM ex: flash Debug 

setlocal

REM Default values
set "build_type=Debug"
set "sn=0670FF3632524B3043205426"
set "ws_root=C:\Users\Sheen\Desktop\Embedded_System\I2C_Temp_RAM\Bare_Metal_ABF_ConsoleCommandTtys"
set "image_file=%ws_root%\%build_type%\Bare_Metal_ABF_ConsoleCommandTtys.bin"

REM Parse arguments
if not [%1]==[] set "build_type=%1"
if not [%2]==[] set "sn=%2"

set "flash_tool=C:\Program Files\STMicroelectronics\STM32Cube\STM32CubeProgrammer\bin\STM32_Programmer_CLI"
set "flash_start_addr=0x08000000"

REM Flash command
"%flash_tool%" --connect port=SWD sn=%sn% --download "%image_file%" %flash_start_addr% -hardRst