# ESP32-C3 开发项目

## 板子信息

**型号**：京芯 CORE-ESP32-C3
**参考文档**：https://wiki-zh.luatos.org/chips/esp32c3/board.html

### 板载资源
| 资源 | 说明 |
|------|------|
| D4 LED | GPIO12，高电平点亮 |
| D5 LED | GPIO13，高电平点亮 |
| BOOT 按钮 | GPIO9，上电前不能下拉 |
| RST 按钮 | 复位 |
| USB 转串口 | CH343P 芯片 |
| Flash | 4MB，DIO 模式 |

### 可用 GPIO
`0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 19`
- GPIO11：flash VDD 引脚，不要使用
- GPIO18/19：部分版本为 USB 保留
- GPIO0/1：UART0 TX/RX

---

## 项目配置

**platformio.ini 必须包含**：
```ini
[env:esp32-c3-devkitm-1]
platform = espressif32
board = esp32-c3-devkitm-1
framework = arduino
board_build.flash_mode = dio   # 必须！否则 GPIO12/13 被 flash 占用无法使用
```

### 已知问题
- **IDE 报错 `Arduino.h not found`**：clang 语言服务器找不到 PlatformIO 头文件，属正常现象，`pio run` 实际编译不受影响，忽略即可
- **FastLED 3.7.x 编译报错**：音频模块与当前 ESP-IDF 不兼容，使用 `fastled/FastLED @ 3.6.0`
- **GPIO12/13 写入无效**：platformio.ini 缺少 `board_build.flash_mode = dio`

---

## 学习路线

> 每个阶段都建立在上一阶段的基础上，OLED 装上之后可以贯穿后续所有项目作为调试屏使用。
> 推荐额外硬件（约 30 元）：SSD1306 OLED 屏、SHT30 温湿度传感器、无源蜂鸣器、杜邦线若干。

---

### 第一阶段：GPIO 基础（纯板载，无需额外硬件）

目标：理解数字输入输出、PWM、状态机的基本概念。

- [x] **LED 闪烁**：`digitalWrite` 控制 D4/D5 交替亮灭
- [x] **PWM 调光**：`analogWrite` 控制亮度（0~255）
- [x] **呼吸灯**：用 `sin()` 或线性递增让亮度平滑变化
- [ ] **按钮读取**：`digitalRead` 读取 BOOT 按钮（GPIO9）
- [ ] **按钮防抖**：软件延时防抖，避免一次按下触发多次
- [ ] **按钮控制 LED**：按一下亮，再按一下灭（需要状态变量）

学到的核心概念：`pinMode` / `digitalWrite` / `digitalRead` / `analogWrite`，上拉下拉电阻，软件防抖原理。

---

### 第二阶段：串口与调试习惯

目标：学会用串口输出调试信息，这是嵌入式开发最重要的基本功。

- [ ] **串口打印**：`Serial.begin(115200)` + `Serial.println()` 输出变量值
- [ ] **串口接收命令**：读取串口输入，根据命令控制 LED（'1' 开，'0' 关）
- [ ] **格式化输出**：`Serial.printf()` 打印传感器数值、时间戳等

学到的核心概念：UART 协议，波特率，串口调试思维（printf 调试法）。

---

### 第三阶段：外接模块——输出设备

目标：学会 I2C 协议，能驱动显示屏，建立「有屏幕可以看」的开发习惯。

- [ ] **无源蜂鸣器**：PWM 控制频率，播放 do re mi 音阶
  - 接线：蜂鸣器正极接任意 GPIO，负极接 GND
- [ ] **OLED 显示屏（SSD1306，I2C）**：显示文字、数字
  - 接线：SDA→GPIO4，SCL→GPIO5，VCC→3.3V，GND→GND
  - 库：`adafruit/Adafruit SSD1306`
- [ ] **OLED 显示动画**：滚动文字、进度条、自定义图标

学到的核心概念：I2C 协议（地址、SDA/SCL），库的使用方式，显示坐标系。

---

### 第四阶段：外接模块——输入传感器

目标：学会读取真实世界的数据，并把它显示出来。

- [ ] **温湿度传感器 SHT30（I2C）**：读取温度和湿度
  - 接线：与 OLED 共用同一 I2C 总线（GPIO4/5）
  - 库：`sensirion/arduino-sht`
- [ ] **OLED 显示温湿度**：把传感器数据实时显示到屏幕上
- [ ] **ADC 读取电压**：`analogRead()` 读取电位器或光敏电阻
  - 可用引脚：GPIO0(ADC0)、GPIO1(ADC1)、GPIO4(ADC4)

学到的核心概念：I2C 多设备挂载，ADC 模数转换，传感器数据解析。

---

### 第五阶段：WiFi 网络

目标：让板子连上互联网，理解网络通信的基本原理。

- [ ] **连接 WiFi**：`WiFi.begin(ssid, password)`，打印 IP 地址
- [ ] **Web 服务器**：手机浏览器打开板子 IP，控制 LED 开关
  - 学到：HTTP 协议，GET/POST 请求，HTML 基础
- [ ] **HTTP GET 请求**：联网获取天气 API 数据（JSON 解析）
  - 推荐 API：心知天气（免费）或 OpenWeatherMap
- [ ] **NTP 时间同步**：从网络获取准确时间，OLED 显示时钟
- [ ] **天气时钟综合项目**：OLED 同时显示时间 + 温湿度 + 天气

学到的核心概念：TCP/IP，HTTP 协议，JSON 解析，DNS 解析，ArduinoJson 库。

---

### 第六阶段：物联网（IoT）

目标：把数据送到云端，实现远程监控和控制。

- [ ] **MQTT 基础**：连接公共 Broker（broker.emqx.io），发布/订阅消息
- [ ] **接入 Home Assistant**：温湿度数据在家庭自动化平台中显示
- [ ] **接入阿里云 IoT / 腾讯云 IoT**：数据上云，手机 App 查看
- [ ] **OTA 空中升级**：WiFi 远程推送新固件，无需连 USB

学到的核心概念：MQTT 协议，Broker，Topic，QoS，物联网平台架构。

---

### 第七阶段：BLE 蓝牙

目标：理解短距离无线通信，实现手机与板子直连。

- [ ] **BLE 广播**：板子持续广播设备名，手机 nRF Connect App 扫描到
- [ ] **BLE GATT 服务**：手机发送字符串命令控制 LED
- [ ] **BLE 传感器数据上报**：温湿度数据通过 BLE notify 推送到手机

学到的核心概念：BLE 与经典蓝牙的区别，GATT 协议，Service / Characteristic / UUID。

---

### 第八阶段：低功耗与工程化

目标：做一个可以真正部署的产品，而不只是 Demo。

- [ ] **Deep Sleep**：睡眠模式下电流降到 μA 级，定时唤醒
- [ ] **低功耗环境监测站**：每 5 分钟唤醒 → 采集温湿度 → MQTT 上报 → 继续睡眠
- [ ] **断线重连机制**：WiFi 断开自动重连，看门狗定时器防止死机
- [ ] **文件系统（SPIFFS/LittleFS）**：把配置（WiFi 密码）存到 Flash，避免硬编码

学到的核心概念：功耗管理，RTC 内存，看门狗，Flash 文件系统，工程健壮性。

---

## 概念笔记

### PWM（脉冲宽度调制）
LED 只能全亮或全灭，PWM 通过快速开关（~1 kHz）并控制每周期"开"的时间占比（占空比）来模拟亮度。`analogWrite(pin, 100)` 中的 `100` 就是占空比值，范围 0~255。

### TTL 串口与 USB 转串口
UART 协议只规定数据格式，TTL 是其使用的电平标准（3.3V/5V 表示逻辑 1，0V 表示逻辑 0）。ESP32-C3 的 UART 引脚输出 TTL 电平，板载 CH343P 芯片负责将其转换为 USB 信号，这样电脑才能通过 USB 线烧录和收发串口数据。

### 波特率
串口每秒传输的 bit 数。收发双方必须设置相同波特率，否则读到乱码。常用 115200 bps。ESP32 启动日志默认用 921600，与用户代码的 `Serial.begin(115200)` 是两套独立配置，混用会乱码。串口日志刷得太快是因为打印频率太高，加 `delay()` 或减少打印量即可。

---

## 当前进度

- [x] 项目初始化，platformio.ini 配置完成
- [x] D4/D5 LED 交替闪烁
- [x] PWM 调光
- [x] 呼吸灯（sin 曲线，D4/D5 反相）

---

## 常用命令

```bash
# 编译
pio run

# 编译并烧录
pio run --target upload

# 串口监视器
pio device monitor --baud 115200

# 清除缓存重新编译
pio run --target clean && pio run
```
