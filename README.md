# 基于 FreeRTOS 的 STM32 多功能健康手表

> STM32F103 + FreeRTOS 多任务健康监测与随身终端，对应简历项目：**基于 FreeRTOS 的 STM32 多功能健康手表**。

## 1. 项目简介

以 STM32F103 为主控，基于 CubeMX + FreeRTOS 构建多任务实时系统，整合：

- **心率检测**（ADC 采集光学心率模块信号）
- **环境光感知**（光敏传感器 ADC，屏幕亮度手动 / 自动调节）
- **数据存储**（W25Q64 Flash、SD 卡，SPI 驱动）
- **人机交互**（多功能按键、屏幕显示、电子书阅读）

通过任务划分与队列／信号量同步，实现心率监测、环境光采集、存储读写、UI 响应与背光控制等任务的并发执行。

## 2. 目录结构

```text
freertos-stm32-smart-watch/
├── firmware/
│   └── Core/
│       ├── Inc/               # FreeRTOSConfig.h、外设头文件
│       └── Src/               # freertos.c、main.c、adc.c、spi.c、dma.c、tim.c、gpio.c
├── docs/
│   └── BOM_多功能手表.xlsx    # 元器件清单
├── .gitignore
└── README.md
```

## 3. 关键实现

- **任务划分**：按实时性要求分配优先级，心率与显示刷新为高优先级，存储与光照采样为低优先级；
- **任务通信**：队列传递采样数据，信号量保护 SPI 总线与显示资源，避免多任务竞态；
- **外设驱动**：ADC 采集心率与环境光，SPI 驱动 W25Q64 Flash 与 SD 卡，GPIO / PWM 控制屏幕背光；
- **时间基准**：`stm32f1xx_hal_timebase_tim.c` 使用 TIM 提供 FreeRTOS 系统节拍。

关键代码入口：`firmware/Core/Src/freertos.c`（任务创建与调度）、`firmware/Core/Inc/FreeRTOSConfig.h`（调度参数配置）。

## 4. 复现方式

1. 使用 STM32CubeMX 打开 `.ioc` 工程（或按 `Core/Inc` 配置新建 STM32F103C8T6 工程，启用 FreeRTOS + ADC + SPI + TIM + DMA）；
2. 将 `firmware/Core/Src` 与 `firmware/Core/Inc` 中业务代码拷贝至工程对应目录；
3. 按 `docs/BOM_多功能手表.xlsx` 焊接外设，编译下载；
4. 通过串口或板载按键切换心率监测、电子书与亮度模式。

## 5. 说明

本仓库保留 CubeMX 生成的 HAL 底层文件与本人编写的任务／驱动逻辑，便于面试时直接对照简历项目查阅；BOM 表格可直接用于复刻硬件。

## License

MIT © 2026 Zhou Meichen
