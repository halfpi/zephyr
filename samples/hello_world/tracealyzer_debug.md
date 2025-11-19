# Tracealyzer RTT 调试指南

## 问题：Session started 但没有数据

### 检查清单

#### 1. 确认 RTT 连接
在 Tracealyzer 中检查日志窗口（View → Log），应该看到：
```
RTT connected
Control block found at 0x20000410
Channel 1 (up) configured
Channel 1 (down) configured
```

#### 2. 确认程序正在运行
```bash
# 查看串口输出
minicom -D /dev/ttyACM0 -b 115200
# 或
screen /dev/ttyACM0 115200

# 应该看到 "Hello World!" 每秒打印一次
```

#### 3. 检查 RTT Control Block 地址
```bash
cd /home/lu/zephyrproject/zephyr
source ../.venv/bin/activate
/home/lu/zephyr-sdk-0.17.4/arm-zephyr-eabi/bin/arm-zephyr-eabi-nm build/zephyr/zephyr.elf | grep "_SEGGER_RTT"

# 输出应该是：
# 20000410 B _SEGGER_RTT
```

#### 4. 使用 J-Link Commander 测试 RTT
如果有 J-Link，可以用 J-Link Commander 测试：
```bash
JLinkExe -device STM32H563ZI -if SWD -speed 4000
# 在 J-Link Commander 中：
r          # 复位目标
g          # 运行
exec SetRTTAddr 0x20000410
exec SetRTTSearchRanges 0x20000410 0x1000
```

#### 5. 增加 RTT 缓冲区大小
如果数据产生太快，编辑 prj.conf：
```conf
CONFIG_PERCEPIO_TRC_CFG_STREAM_PORT_RTT_UP_BUFFER_SIZE=10000
```

#### 6. 检查 Tracealyzer 版本
确保使用的是 Tracealyzer 4.6 或更高版本，支持 PSF 格式。

#### 7. 尝试 RTT Viewer 测试
使用 SEGGER RTT Viewer 确认 RTT 通道是否正常工作：
- Channel 0: 普通 printf 输出
- Channel 1: Tracealyzer 数据

#### 8. 常见问题

**问题：** "Unable to connect to target"
- 检查调试器连接
- 确认目标板供电
- 尝试降低 SWD 速度

**问题：** "No RTT control block found"
- 确认地址 0x20000410 正确
- 尝试使用 "Search Range" 模式

**问题：** "Lost events" 警告
- 增加 RTT_UP_BUFFER_SIZE
- 使用独立 J-Link 探针（板载 ST-LINK 较慢）

**问题：** Tracealyzer 显示空白或没有线程
- 确认 CONFIG_THREAD_NAME=y
- 确认 CONFIG_DEBUG_THREAD_INFO=y
- 让程序运行几秒钟再停止录制

## 当前配置摘要

```
RTT Control Block: 0x20000410
Zephyr Version: 4.3.0
Start Mode: AUTO_START (自动启动)
RTT Up Buffer: 5000 bytes
RTT Down Buffer: 32 bytes
System Clock: 250 MHz
FLASH: 28904 bytes (1.38%)
RAM: 14928 bytes (5.69%)
```

## 推荐的工作流程

1. 编译固件：`west build -b nucleo_h563zi samples/hello_world`
2. 烧录固件：`west flash`
3. 等待 2-3 秒让程序启动
4. 打开 Tracealyzer
5. 配置 RTT 地址 0x20000410
6. 点击 "Start Recording"
7. 运行 10-15 秒
8. 点击 "Stop Recording"
9. 查看跟踪数据

