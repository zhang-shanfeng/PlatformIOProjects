# STM32F103C8T6 项目

开发环境: 

- WSL2(Ubuntu) 
- VSCode
- PlatformIO
- STM32F103C8T6 最小核心板
- CMSIS-DAP
- usbipd-win 用于将 USB设备映射到 WSL 中

虚拟串口和调试器是同一个复合设备，都是 `/dev/ttyACM0`（我的CMSIS-DAP 映射到 WSL 中的设备）。

## platformio.ini

```ini
; PlatformIO Project Configuration File
;
;   Build options: build flags, source filter
;   Upload options: custom upload port, speed and extra flags
;   Library options: dependencies, extra library storages
;   Advanced options: extra scripting
;
; Please visit documentation for the other options and examples
; https://docs.platformio.org/page/projectconf.html

[env:genericSTM32F103C8]
platform = ststm32
board = genericSTM32F103C8
framework = arduino
upload_protocol = cmsis-dap
debug_tool = cmsis-dap
monitor_port = /dev/ttyACM0
monitor_speed = 115200
build_flags = 
	-D PIN_SERIAL2_TX=PA2
	-D PIN_SERIAL2_RX=PA3
lib_deps = stm32duino/STM32duino FreeRTOS@^10.3.3

```
