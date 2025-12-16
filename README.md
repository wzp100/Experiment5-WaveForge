# Experiment5 - WaveForge（STM32 + DAC0832 波形发生器）
## 版本信息
Proteus版本:8.17 SP2
CubeIDE版本:2.0
CubeMX版本:6.16.7
## 简介
本仓库包含一套“波形发生器”实验工程：使用 `STM32F103R6` 通过 8 位并行总线驱动 `DAC0832` 输出模拟波形，并配套 `Proteus` 工程用于仿真验证。
![alt text](docs/image/README/image-4.png)

## 目录

- [主要功能](#主要功能)
- [快速开始](#快速开始)
- [硬件/引脚说明](#硬件引脚说明与代码一致)
- [波形实现说明](#波形实现说明)
- [项目文件结构](#项目文件结构重要)
- [关键代码入口](#关键代码入口)
- [常见问题](#常见问题troubleshooting)

## 主要功能

- 4 种波形输出（按键选择）
  - `KEY1`：锯齿波（0 → 255 循环）
  - `KEY2`：三角波（0 → 255 → 0 往返）
  - `KEY3`：方波（0/255 交替）
  - `KEY4`：正弦波（256 点查表）
- `TIM1` 作为 1 MHz 计数器，提供 `delay_us()` 微秒延时，控制采样输出速率
- `STM32CubeIDE + HAL` 工程（包含 `CubeMX .ioc`），可直接编译生成 `hex/elf/bin`

![alt text](docs/image/README/image.png)
![alt text](docs/image/README/image-1.png)
![alt text](docs/image/README/image-2.png)
![alt text](docs/image/README/image-3.png)
## 快速开始

### 1) STM32 工程编译（STM32CubeIDE）

1. 使用 STM32CubeIDE 打开目录 `stm32/`（工程名为 `experiment5`）
2. 直接 Build
3. 产物默认在 `stm32/Debug/`：`experiment5.hex`、`experiment5.elf`、`experiment5.bin`

> 备注：本工程使用 `STM32CubeMX 6.16.1` 生成配置，固件包为 `STM32Cube FW_F1 V1.8.6`（见 `stm32/experiment5.ioc`）。

可选：如果已配置 `GNU Tools for STM32` 工具链，也可以直接在 `stm32/Debug/` 下运行 `make`（工程已生成 `makefile`）。

### 2) Proteus 仿真运行

1. 使用 Proteus 打开 `proteus/WaveForge.pdsprj`
2. 将 MCU 的程序文件指向 `stm32/Debug/experiment5.hex`（如工程未自动关联）
![alt text](docs/image/README/image-5.png)
3. 运行仿真，使用按键 `KEY1~KEY4` 切换波形，在示波器/虚拟仪表上观察 DAC 输出

## 硬件/引脚说明（与代码一致）

工程默认使用以下 GPIO 分配（具体可在 `stm32/experiment5.ioc` 查看/修改）：

### 按键（输入，上拉，低电平有效）

| 功能 | STM32 引脚 | 方向 | 逻辑 |
|---|---|---|---|
| `KEY1` | `PC1` | 输入 | 按下为 `0`（`GPIO_PIN_RESET`） |
| `KEY2` | `PC2` | 输入 | 按下为 `0` |
| `KEY3` | `PC3` | 输入 | 按下为 `0` |
| `KEY4` | `PC4` | 输入 | 按下为 `0` |

### DAC0832（8 位数据 + 控制线）

| 功能 | STM32 引脚 | 方向 | 说明 |
|---|---|---|---|
| `D0..D7` | `PB0..PB7` | 输出 | 8 位并行数据总线（代码直接写 `GPIOB->ODR` 低 8 位） |
| 控制线 1 | `PA1` | 输出 | DAC0832 写/锁存控制（见 `stm32/BSP/DAC0832/dac0832.c`） |
| 控制线 2 | `PA2` | 输出 | DAC0832 写/锁存控制（见 `stm32/BSP/DAC0832/dac0832.c`） |

> 提示：`dac0832.c` 中会将 `PA1/PA2` 拉低 → 写入 `PB0..PB7` → 再拉高，实际接线请对应 DAC0832 的控制引脚定义（不同原理图命名可能不同）。

### 定时器（用于微秒延时）

- 使用 `TIM1` 计数，`Prescaler = 8-1`，在 `HSI=8MHz` 条件下计数频率约为 `1MHz`（1 tick ≈ 1 µs）
- `delay_us()` 实现在 `stm32/BSP/TIM/delay.c`

## 波形实现说明

波形生成核心函数为 `Wave_Generater(opt)`（位于 `stm32/BSP/DAC0832/dac0832.c`）：

- 锯齿波/正弦波：256 点循环输出
- 三角波：在 `0..255` 之间往返
- 方波：0/255 交替输出

输出频率由每个采样点的 `delay_us(...)` 决定：

- 想提高频率：减小延时（或使用定时器中断/DMA 等方式做“硬实时”输出）
- 想更平滑：增加采样点数（例如正弦表从 256 点扩展到 512/1024 点）

## 项目文件结构（重要）

```
.
├─README.md
├─proteus/                      # Proteus 仿真工程
│  ├─WaveForge.pdsprj           # Proteus 主工程文件
│  ├─WaveForge.pdsprj.*.workspace
│  ├─.gitignore
│  └─Project Backups/           # Proteus 自动备份
└─stm32/                        # STM32CubeIDE 工程（含 CubeMX 配置）
   ├─experiment5.ioc            # CubeMX 配置（GPIO/TIM/时钟等）
   ├─Core/                      # CubeIDE 生成的主工程代码
   │  ├─Inc/                    # 头文件（main.h、gpio.h、tim.h...）
   │  ├─Src/                    # 源文件（main.c、gpio.c、tim.c...）
   │  └─Startup/                # 启动文件
   ├─BSP/                       # 自定义板级支持包（本实验核心）
   │  ├─DAC0832/                # DAC0832 驱动与波形生成
   │  ├─KEY/                    # 按键扫描
   │  └─TIM/                    # delay_us() 微秒延时
   ├─Drivers/                   # CMSIS + STM32F1 HAL 驱动
   ├─Debug/                     # 编译输出目录（可重新生成）
   └─STM32F103R6TX_FLASH.ld     # 链接脚本
```

## 关键代码入口

- 主循环与按键选择：`stm32/Core/Src/main.c`
- 波形输出与 DAC 写入：`stm32/BSP/DAC0832/dac0832.c`
- 微秒延时（TIM1）：`stm32/BSP/TIM/delay.c`
- GPIO 初始化（PB0..PB7、PA1/PA2、PC1..PC4）：`stm32/Core/Src/gpio.c`

## 踩坑记录

- 由于proteus版本问题，可能会导致stm32的仿真出现很多原来版本能用但是新版本就不行的问题。我这次踩到最大的坑是输入上拉问题，我在cubex设置PC引脚上拉，但是我又外接了上拉电阻。这就导致我再如何接地也无法让GPIO口输入低电平，这浪费了我很大的时间。后面删上拉电路即可完美实现。



## 常见问题（Troubleshooting）

- 看不到波形/幅度不对：确认 DAC0832 参考电压/输出端后级（如运放、滤波）以及 `PB0..PB7` 位序是否与原理图一致
- 按键没反应：本工程按键为上拉输入、低电平有效（按下读取为 `RESET`）
- 波形频率不稳定：当前为“主循环 + 延时”方式，受编译优化与循环路径影响；需要更稳定输出可改为定时器中断驱动或 DMA
