# 电控组第三次培训作业

- 姓名：**崔羡源**
- 学号：**20253002044**

## 串口协议与反馈

USB-TTL 使用 USART1：PA9 为 TX，PA10 为 RX，串口参数为 115200、8N1。发送指令时选择 HEX，每包 6 字节，不附加换行：

```text
AA RUN DIR STEP_L STEP_H CHECK
```

`RUN`：00 暂停、01 运行；`DIR`：00 正向、01 反向；`STEP_L` 和 `STEP_H` 为间隔毫秒数的低、高字节，允许 100～2000 ms；`CHECK` 为前五个字节相加后取低 8 位。例如运行、正向、300 ms：`AA 01 00 2C 01 D8`。

状态变化后，程序以英文文本反馈，例如 `STATE=RUN,DIR=FWD,STEP=300,LED=1`。本工程使用 UART DMA 发送反馈，不对每次切灯打印日志。

## UART DMA 发送关键代码

USART1 的 TX 使用 STM32F1 的 DMA1 通道 4，方向为内存到外设，按字节递增读取缓冲区：

```c
hdma_usart1_tx.Instance = DMA1_Channel4;
hdma_usart1_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
hdma_usart1_tx.Init.PeriphInc = DMA_PINC_DISABLE;
hdma_usart1_tx.Init.MemInc = DMA_MINC_ENABLE;
hdma_usart1_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
hdma_usart1_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
hdma_usart1_tx.Init.Mode = DMA_NORMAL;
HAL_DMA_Init(&hdma_usart1_tx);
__HAL_LINKDMA(&huart1, hdmatx, hdma_usart1_tx);
```

配置 UART DMA 的传输数据后，发送前将 `transmit_busy` 状态位置为 1，防止 DMA 发送期间缓冲区被再次写入而造成数据撕裂。DMA 完成后，HAL 调用 `HAL_UART_TxCpltCallback()`，程序清除忙碌状态位，允许发送下一条反馈。UART 接收仍使用中断，DMA 只用于发送。

## 硬件 I²C 选做说明

开启硬件 I²C 后，可以将 OLED 驱动中的软件 I²C 控制函数替换为硬件 I²C 对应函数；也可以在驱动函数中同时保留软件 I²C 和硬件 I²C 实现，并通过状态位选择当前使用的 I²C 方式。采用后一种方式时，上层函数只需在调用时向对应的状态位参数传入选择值即可。

目前暂时只完成了软件 I²C 版本。

## 演示视频

- [演示视频 1](videos/0ebfa95e2458be10bb5c4ac423f994db.mp4)
- [演示视频 2](videos/ff3bc10a49bb4c22ef9c0c537e5e7b20.mp4)

## 参考资料与驱动来源

- STM32F1 HAL/CMSIS：STM32CubeF1 FW_F1 V1.8.7。
- SSD1306 OLED 显示控制参考：[4ilo/ssd1306-stm32HAL](https://github.com/4ilo/ssd1306-stm32HAL)（MIT License）和 [afiskon/stm32-ssd1306](https://github.com/afiskon/stm32-ssd1306)（MIT License）。本工程自行实现软件 I²C 传输层，以满足作业要求。


