# badminton-pickup-robot

🎯 **羽毛球自动拾取机器人**：基于 STM32F407 + FreeRTOS 的麦克纳姆轮全向移动底盘，通过视觉识别自动寻球并拾取羽毛球。支持视觉自动导航、PS2 手柄控制、手机 APP 控制三种模式。

## 硬件平台

- **主控**: STM32F407VET6 (Cortex-M4, 168MHz)
- **电机**: 4路麦克纳姆轮 (Mecanum Wheel)
- **传感器**: 4路编码器 (Encoder)
- **通信**: USB-CDC 虚拟串口、UART4 (视觉模块)
- **遥控**: PS2 无线手柄
- **视觉**: OpenMV / 视觉模块 (UART 通信)

## 软件架构

```
┌─────────────────────────────────────────┐
│              FreeRTOS 任务层              │
├───────────┬──────────┬──────────────────┤
│ 控制任务   │ 通信任务  │  传感器任务       │
│ (PID控制)  │ (USB/UART)│  (编码器采集)     │
├───────────┴──────────┴──────────────────┤
│           STM32 HAL 驱动层               │
├─────────────────────────────────────────┤
│          STM32F407 硬件平台              │
└─────────────────────────────────────────┘
```

## 控制模式

| 模式 | 说明 |
|------|------|
| `mode = 0` | 自动模式 - 视觉导航 |
| `mode = 1` | APP 控制 - USB CDC 通信 |
| `mode = 2` | PS2 手柄控制 |

## 核心功能

- **PID 速度控制**: 增量式 PID 闭环控制
- **麦克纳姆轮解算**: 全向运动学分解 (vx, vy, wz → 4轮转速)
- **编码器测速**: 4路编码器实时速度反馈
- **PS2 手柄解析**: 无线手柄信号解析与映射
- **视觉通信**: UART 与视觉模块双向通信
- **USB CDC**: 虚拟串口与上位机/APP 通信

## 目录结构

```
badminton-pickup-robot/
├── Core/                   # STM32CubeMX 生成的内核文件
│   ├── Inc/                # 头文件 (FreeRTOSConfig, main, gpio, spi 等)
│   └── Src/                # 源文件 (main, freertos, 中断服务等)
├── Drivers/                # HAL 驱动库
│   ├── CMSIS/              # Cortex-M4 CMSIS
│   └── STM32F4xx_HAL_Driver/
├── Middlewares/            # 中间件
│   ├── Third_Party/FreeRTOS/   # FreeRTOS 内核
│   └── ST/STM32_USB_Device_Library/
├── USB_DEVICE/             # USB CDC 配置
├── User_Code/              # 用户自定义代码
│   ├── Inc/                # Encoder, Motor, PID, PS2, VI_Uart
│   └── Src/                # 各模块实现
├── cmake/                  # CMake 辅助脚本 (STM32CubeMX 生成)
├── CMakeLists.txt          # CMake 构建配置
├── CMakePresets.json       # CMake 预设
├── STM32F407XX_FLASH.ld    # 链接脚本
├── startup_stm32f407xx.s   # 启动文件
└── test_1.ioc              # STM32CubeMX 工程文件
```

## 开发环境

- **IDE**: CLion / STM32CubeIDE
- **构建工具**: CMake 3.22+ + Ninja
- **工具链**: `arm-none-eabi-gcc` (GNU Arm Embedded Toolchain)
- **调试器**: ST-Link V2 / J-Link
- **代码生成**: STM32CubeMX

### 构建步骤

```bash
# 使用 CMake Presets
cmake --preset Debug
cmake --build build/Debug

# 或手动配置
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_TOOLCHAIN_FILE=cmake/gcc-arm-none-eabi.cmake
cmake --build build
```

### 烧录

```bash
# 使用 ST-Link (OpenOCD)
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg \
  -c "program build/Debug/test_1.hex verify reset exit"

# 或使用 STM32CubeProgrammer
STM32_Programmer_CLI -c port=SWD -w build/Debug/test_1.hex -v -rst
```

## 硬件接线

| 外设 | STM32 引脚 | 说明 |
|------|-----------|------|
| 电机 PWM1-4 | TIM1/TIM8 CH | 4路 PWM 输出 |
| 编码器 1-4 | TIM2/TIM3/TIM4/TIM5 | 编码器模式输入 |
| PS2 手柄 | SPI3 | 无线手柄接收器 |
| 视觉模块 | UART4 | OpenMV 通信 |
| USB CDC | USB_OTG_FS | 虚拟串口 |
| 调试串口 | USART1 | printf 调试输出 |

## License

本项目代码部分基于 STM32CubeMX 生成，ST 驱动和 FreeRTOS 中间件遵循各自的许可证。

用户自定义代码 (`User_Code/`) 采用 MIT License。
