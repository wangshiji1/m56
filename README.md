# 环境监测仪调试工具

基于 Qt 开发的 Windows、Linux 双端通用环境监测仪调试工具。

## 功能特性

- **双连接方式**：支持有线（串口）和无线（TCP）两种方式连接硬件设备
- **数据监测**：实时读取温湿度、PM值（PM1.0/PM2.5/PM10）、气体浓度（CO2/TVOC/甲醛）等监测数据
- **参数配置**：在线修改设备采样频率、上报地址、报警阈值等参数
- **固件升级**：支持本地固件文件升级，带进度显示
- **日志管理**：运行日志实时查看、筛选、导出功能
- **多设备适配**：支持同系列多款监测硬件（A1/A2/B1系列）

## 开发环境

- Qt 5.15+ 或 Qt 6.x
- 编译器：
  - Windows: MSVC 2019+ / MinGW 8.1+
  - Linux: GCC 7.5+
- 依赖模块：core, gui, widgets, serialport, network

## 编译方法

### Windows

```bash
mkdir build
cd build
qmake ..\EnvMonitorTool.pro
nmake
# 或者使用 mingw32-make
```

### Linux

```bash
mkdir build
cd build
qmake ../EnvMonitorTool.pro
make
```

## 项目结构

```
m56/
├── EnvMonitorTool.pro          # Qt 项目文件
├── README.md                   # 项目说明
├── src/                        # 源代码目录
│   ├── main.cpp               # 程序入口
│   ├── mainwindow.cpp/h       # 主窗口
│   ├── communication/         # 通信模块
│   │   ├── communicationbase.cpp/h  # 通信基类
│   │   ├── serialportmanager.cpp/h  # 串口管理
│   │   └── tcpmanager.cpp/h   # TCP 网络管理
│   ├── device/                # 设备管理模块
│   │   ├── deviceinfo.cpp/h   # 设备信息定义
│   │   └── devicemanager.cpp/h # 设备管理器
│   ├── dataparser/            # 数据解析模块
│   │   └── dataparser.cpp/h   # JSON 数据解析
│   ├── widgets/               # UI 组件
│   │   ├── datadisplaywidget.cpp/h  # 数据展示
│   │   ├── deviceconfigwidget.cpp/h # 参数配置
│   │   ├── firmwareupdatewidget.cpp/h # 固件升级
│   │   └── logwidget.cpp/h    # 日志管理
│   └── utils/                 # 工具类
│       ├── logger.cpp/h       # 日志系统
│       └── helper.cpp/h       # 辅助函数
├── ui/                         # UI 界面文件
└── resources/                  # 资源文件
    ├── resources.qrc
    └── styles/style.qss       # 样式表
```

## 通信协议

设备通信采用 JSON 格式，示例数据格式如下：

### 传感器数据上报

```json
{
  "type": "sensor_data",
  "temperature": 25.5,
  "humidity": 60.2,
  "pm1_0": 12.5,
  "pm2_5": 18.3,
  "pm10": 25.0,
  "co2": 800,
  "tvoc": 50.5,
  "formaldehyde": 0.03
}
```

### 设备信息上报

```json
{
  "type": "device_info",
  "device_id": "EM-001",
  "device_name": "环境监测仪-A1",
  "model": "A1",
  "firmware_version": "v1.2.0",
  "hardware_version": "v1.0"
}
```

## 许可证

本项目仅供内部使用。
