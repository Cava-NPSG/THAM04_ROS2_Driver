# THAM04 RTK ROS2 Driver

## 项目概述

本项目是为THAM04 RTK模块开发的ROS2节点驱动，用于解析RTK模块输出的NMEA数据并发布符合`sensor_msgs/NavSatFix`格式的定位消息。

## 功能特性

- 支持从RTK模块读取NMEA数据
- 解析GGA消息并转换为NavSatFix格式
- 发布定位数据到`/nav_sat/fix`话题
- 支持配置串口端口参数
- 支持移动站和基准站串口配置

## 系统要求

- ROS2 Humble或更高版本
- C++14或更高版本
- Linux操作系统

## 安装和使用

### 1. 克隆项目

```bash
git clone <repository-url>
cd tham04_rtk_ros2
```

### 2. 编译项目

```bash
colcon build
```

### 3. 激活环境

```bash
source install/setup.bash
```

### 4. 启动节点

```bash
ros2 launch tham04_rtk_ros2 rtk_launch.py
```

## 配置参数

| 参数 | 描述 | 默认值 |
|------|------|--------|
| rover_port | 移动站串口端口 | /dev/ttyS7 |
| base_port | 基准站串口端口 | /dev/ttyS3 |

## 话题发布

| 话题名称 | 消息类型 | 描述 |
|----------|----------|------|
| /nav_sat/fix | sensor_msgs/NavSatFix | 包含纬度、经度、海拔高度等定位信息 |

## 硬件连接

- **移动站**：连接到RTK模块的移动站串口，波特率460800
- **基准站**：连接到RTK模块的基准站串口，波特率115200

## 故障排除

### 串口无法打开
- 检查串口权限：`sudo chmod 666 /dev/ttyS7 /dev/ttyS3`
- 确保用户在dialout组中：`sudo usermod -a -G dialout $USER`

### 无定位数据
- 检查RTK模块是否正常工作
- 确保天线连接良好
- 检查串口接线是否正确

## 许可证

Apache License 2.0