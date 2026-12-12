# 智能天气时钟（裸机）

> STM32F103C8T6 + ESP32-C3-Supermini,集时间显示、室内温湿度、室外天气于一体的桌面天气时钟。

项目采用基于 SysTick 的 1ms 定时器轮询框架，将业务划分为多个独立的时间片（如屏幕刷新、数据采集、网络轮询），实现多任务分时调度，保证系统流畅运行。针对 TFT 屏幕的 UI 渲染，利用SPI + DMA驱动，在 DMA 传输期间 CPU 可去执行其他轮询任务，避免死等，实现了流畅的界面刷新。在通信方面，通过 USART 串口发送 AT 指令控制 ESP32 模块获取网络天气数据，并使用 I2C 接口读取 AHT20 温湿度传感器。各模块数据解析后，统一由 SysTick 调度进行屏幕刷新显示。

---

## 效果展示

### 主页面

<img width="1476" height="2048" alt="mainpage" src="https://github.com/user-attachments/assets/f4e32e07-f891-4d62-9f3b-b1236109379c" />

### WiFi 连接页

<img width="1405" height="1927" alt="wifipage" src="https://github.com/user-attachments/assets/09e37ed7-9da0-49d9-bab2-a6e352823360" />



---

## 一、所需硬件

| 序号 | 模块 | 型号/说明 |
|------|------|----------|
| 1 | 主控 | STM32F103C8T6 核心板（Cortex-M3, 72 MHz） |
| 2 | WiFi | ESP32-C3-superimini开发板（AT 固件） |
| 3 | 显示屏 | 2寸240×320 TFT LCD，七针 SPI，ST7789 驱动 |
| 4 | 温湿度 | AHT20 传感器（I2C 接口） |
| 5 | 调试器 | ST-Link（下载/调试） |
| 6 | 串口 | CH340 USB 转 TTL（printf 日志输出） |
| 7 | 其他 | 杜邦线若干、USB 数据线 、3.3V 电源 |

---

## 二、硬件接线

> ⚠️ **所有模块必须共地（GND 互联）。**

### 2.1 CH340 串口（USART1，printf 日志输出）

| CH340 | STM32 引脚 | 说明 |
|-------|-----------|------|
| TXD | **PA10** (USART1_RX) | CH340 → STM32 |
| RXD | **PA9** (USART1_TX) | STM32 → CH340 |
| VCC | 3.3V / 5V | 供电 |
| GND | GND | 共地 |

### 2.2 ESP32-C3 WiFi 模块（USART2）

| ESP32-C3 | STM32 引脚 | 说明 |
|----------|-----------|------|
| IO6 (ESP_AT_RX) | **PA2** (USART2_TX) | STM32 → ESP32 |
| IO7 (ESP_AT_TX) | **PA3** (USART2_RX) | ESP32 → STM32 |
| VCC | 3.3V | 供电 |
| GND | GND | 共地 |

通信参数：115200bps,USART2中断

### 2.3 AHT20 温湿度传感器（I2C2）

| AHT20 | STM32 引脚 | 说明 |
|-------|-----------|------|
| SCL | **PB10** (I2C2_SCL) | 时钟线 |
| SDA | **PB11** (I2C2_SDA) | 数据线 |
| VDD | 3.3V | 供电 |
| GND | GND | 共地 |

通信参数：100kHz / 7 位地址 0x38。

### 2.4 TFT 显示屏（SPI2）

| LCD 引脚 | STM32 引脚 | 说明 |
|---------|-----------|------|
| SCL | **PA5** (SPI2_SCK) | 时钟  |
| MOSI |**PA7** (SPI2_MOSI) | 数据发送 |
| CS | **PB0** | 片选 |
| RESET | **PB1** | 复位 |
| DC | **PB5** | 数据/命令 |
| LED/BL | **PB3** | 背光 |
| VCC | 3.3V | 供电 |
| GND | GND | 共地 |

---

## 三、项目结构

```
├── app/                          # 应用层
│   ├── main.c                    # 系统入口
│   ├── app.h                     # 循环函数声明及WIFI相关配置
│   ├── wireless.c                # WiFi 初始化 + 连接管理
│   ├── weather.c / weather.h     # 天气 JSON 数据解析
│   ├── font/                     # 字模资源（多字号中英文，添加新字在这里加）
│   └── page/                     # 页面显示层（调整布局改这里）
│       ├── start_page.c          # 欢迎页（启动画面）
│       ├── wifi_page.c           # WiFi 连接等待页
│       ├── mainpage.c            # 主页面（显示时间、温湿度、天气）
│       └── err_page.c            # 错误页（初始化失败时显示）
├── Driver/                       # 驱动层（外设底层驱动）
│   ├── st7789/                   # TFT 驱动（SPI + DMA + 信号量）
│   ├── esp_at/                   # ESP32 AT 指令驱动（UART + DMA ）
│   ├── aht20/                    # AHT20 驱动（I2C）
│   ├── rtc/                      # RTC 驱动
│   ├── usart/                    # 调试串口
│   └── cpu_tick/                 # 微秒延时
```

###  目录各文件说明

| 文件/目录 | 层级 | 说明 |
|----------|------|------|
| `wireless.c` | 数据更新层 | WiFi 初始化流程和连接等待 |
| `weather.c` | 数据更新层 | 解析心知天气返回的 JSON 字符串 |
| `wifi.h` | **配置文件** | **修改 WiFi 名称、密码都在这里** |
| `page/` | **页面显示层** | 每个 `.c` 对应一个页面,想调布局、改颜色、换字体改这里 |
| `font/` | 字模资源 | 多字号中英文字体的取模数据,新的字体可以在这里添加对应字模 |

---

## 四、函数调用关系

> 以 `main()` 为起点，分启动阶段和运行时阶段展开。

### 4.1 启动阶段

```
main()
    │
    └─ main_init()                
        ├─ cpu_tick_init()     // 延时函数初始化
        ├─ W25Q64_Init()  //外接FLASH模块初始化
        ├─ usart_init()     // USART1 printf 重定向
        ├─ st7789_init()   //ST7789 LCD屏幕初始化
        ├─ RTC_Init()         // RTC 初始化
        ├─ aht20_init()       // AHT20 初始化 
        │
        ├─ WelcomePage_display() // 欢迎页
        │
        ├─ wireless_Init()
        │   ├─ esp_at_init()      // ESP32 AT 通信初始化
        │   ├─ esp_at_wifi_init()          // AT+RFPOWER=40，AT+CWMODE=1
        │   └─ esp_at_sntp_init()          // AT+CIPSNTPCFG=1,8,\"ntp.aliyun.com\"
        │
        ├─ WifiPage_display()    // WiFi 连接中页面
        │
        ├─ wirless_initwait_connect()    // 阻塞轮询，最多10秒
        │   ├─ esp_at_connect_wifi()  // AT+CWJAP="ssid","pwd"
        │   └─ esp_at_get_wifi_info() // 每100ms查询，直到connected
        │
        ├─ main_loop_Init()    //分时间渲染固定区域初始化
        ├─ main_page_display() // 绘制主页面框架（时间区+室内区+室外区）
       
       
```

### 4.2 运行时阶段

```
main_loop()
    ├─ time_sync()                            // ★ 每24小时
    │   ├─ esp_at_sntp_get_time()             // AT+CIPSNTPTIME?
    │   ├─ RTC_WriteTime()                   // 写入 RTC
    │                    
    ├─ wifi_update()                          // ★ 每30秒
    │   ├─ esp_at_get_wifi_info()             // AT+CWSTATE? + AT+CWJAP?
    │   └─ main_page_redraw_wifi_ssid()       // 渲染WIFI id
    │
    ├─ inner_update()                         // ★ 每10秒
    │   ├─ aht20_start_measurement()          // I2C 写触发命令
    │   ├─ aht20_wait_for_measurement()       // 轮询等完成，vTaskDelay 让出CPU
    │   ├─ aht20_read_measurement()           // I2C 读6字节 → 公式转换
    │   ├─ main_page_redraw_inner_temperature() // 渲染温度
    │   └─ main_page_redraw_inner_humidity()    // 渲染湿度
    │
    └─ outdoor_update()                       // ★ 每30分钟
        ├─ esp_at_http_get(url)               // AT+HTTPCLIENT HTTP GET
        ├─ parse_seniverse_response()         // 解析心知天气 JSON
        ├─ main_page_redraw_outdoor_temperature() // 渲染温度
        └─ main_page_redraw_outdoor_weather_icon() // 渲染湿度
```


## 五、关键设计

| 设计要点 | 说明 |
|---------|------|
| **DMA + 信号量** | SPI用 DMA 搬运，释放 CPU |
| **变化检测** | 每个业务函数用 `memcmp` 对比上次数据，无变化则跳过 UI 刷新 |
---

## 六、如何修改配置

### WiFi 配置

修改 `app.h`：

```c
#define WIFI_SSID   "123456"    // 改为你的 WiFi 名称
#define WIFI_PASSWD "123456"    // 改为你的 WiFi 密码
```

### 天气 API 配置

修改 `app.h`：

```c
#define WEATHER_URL "123456"    // 改为你的心知天气 API 地址（含 key 和 location）
---

## 七、编译与烧录

1. 使用 Keil MDK-ARM 打开 `mdk/` 目录下的工程文件
2. 编译目标：STM32F103C8T6  
3. 通过 **ST-Link**（SWD 接口）下载与调试
4. 串口日志通过 CH340（USART1）输出，波特率 115200
