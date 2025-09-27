# lite_fifo

一个轻量级、可配置的 **FIFO（先进先出）缓冲区** 实现，适用于嵌入式系统。

## 特性
- 支持 **静态或动态缓冲区分配**  LITE_FIFO_DYNAMIC_ALLOC宏控制
- 缓冲区满时可配置 **覆盖写入** 或 **拒绝写入** 策略  LITE_FIFO_OVERWRITE宏控制
- 提供 **临界区保护**（通过锁/解锁宏实现）  LITE_FIFO_CRITICAL_METHOD宏控制临界区等级
- 使用 **环形读写**
- 简洁易用，移植性强

## 目录结构
lite_fifo/
├── inc/
│ ├── lite_fifo.h # 对外公开的 API
│ ├── lite_fifo_cfg.h # 配置文件
├── src/
│ └── lite_fifo.c # 实现文件
├── example.c # 使用示例与测试
