# Dock 模块文档

## 概述

`dock` 模块是鸿蒙 UI 轻量级框架的设备抽象层，负责处理各种硬件设备的输入输出和系统交互。该模块为上层UI组件提供统一的设备访问接口，屏蔽了底层硬件的差异性。

## 模块架构

```
dock/
├── 输入设备管理
│   ├── input_device.h/cpp          # 输入设备基类
│   ├── pointer_input_device.h/cpp  # 指针输入设备
│   ├── key_input_device.h/cpp      # 按键输入设备
│   ├── rotate_input_device.cpp     # 旋转输入设备
│   └── virtual_input_device.h/cpp  # 虚拟输入设备
├── 系统管理
│   ├── focus_manager.cpp           # 焦点管理器
│   ├── global_drag_manager.h/cpp   # 全局拖拽管理器
│   └── vibrator_manager.cpp        # 震动管理器
├── 屏幕设备
│   ├── screen_device.h             # 屏幕设备接口
│   └── screen_device_proxy.h/cpp   # 屏幕设备代理
└── 平台相关
    └── ohos/
        ├── ohos_input_device.h/cpp # OHOS平台输入设备实现
```

## 核心组件详解

### 1. 输入设备管理

#### InputDevice (input_device.h/cpp)
- **功能**: 所有输入设备的基类，定义了设备的通用接口
- **主要方法**:
  - `Read()`: 读取设备数据
  - `DispatchEvent()`: 分发设备事件
- **设计模式**: 模板方法模式，定义了设备处理的标准流程

#### PointerInputDevice (pointer_input_device.h/cpp)
- **功能**: 处理指针类输入设备（触摸屏、鼠标等）
- **核心特性**:
  - 支持多点触控
  - 拖拽事件处理
  - 按压和释放事件管理
  - 长按检测
- **事件类型**:
  - `PRESS`: 按下事件
  - `RELEASE`: 释放事件
  - `DRAG`: 拖拽事件
  - `LONG_PRESS`: 长按事件

#### KeyInputDevice (key_input_device.h/cpp)
- **功能**: 处理物理按键输入
- **特点**:
  - 支持各种按键类型
  - 按键状态管理
  - 与焦点管理器协作

#### RotateInputDevice (rotate_input_device.cpp)
- **功能**: 处理旋转输入设备（如旋转编码器、表冠等）
- **核心算法**:
  - 旋转阈值检测 (`ROTATE_INPUT_THRESHOLD`)
  - 累积旋转量计算
  - 旋转开始/结束状态管理
- **平台差异**:
  - Windows: 阈值为1
  - 其他平台: 阈值为10

#### VirtualInputDevice (virtual_input_device.h/cpp)
- **功能**: 处理虚拟输入设备事件
- **应用场景**: 模拟器、测试环境
- **事件处理**: 直接转发给RootView处理

### 2. 系统管理组件

#### FocusManager (focus_manager.cpp)
- **功能**: 管理UI组件的焦点状态
- **设计模式**: 单例模式
- **核心功能**:
  - 焦点请求和清除
  - 方向性焦点切换（上下左右）
  - 焦点链管理
- **主要方法**:
  - `RequestFocus()`: 请求焦点
  - `ClearFocus()`: 清除焦点
  - `GetFocusedView()`: 获取当前焦点视图

#### GlobalDragManager (global_drag_manager.h/cpp)
- **功能**: 全局拖拽事件管理
- **设计模式**: 单例模式 + 观察者模式
- **核心特性**:
  - 监听器注册/注销机制
  - 优先级管理
  - 事件分发
- **接口定义**:
  - `GlobalDragListener`: 拖拽监听器接口
  - `OnGlobalDragStart()`: 拖拽开始
  - `OnGlobalDrag()`: 拖拽进行中
  - `OnGlobalDragEnd()`: 拖拽结束

#### VibratorManager (vibrator_manager.cpp)
- **功能**: 震动反馈管理
- **设计模式**: 单例模式
- **应用场景**: 触觉反馈、用户交互提示

### 3. 屏幕设备管理

#### ScreenDevice (screen_device.h)
- **功能**: 屏幕设备抽象接口
- **定义内容**:
  - 屏幕操作基本接口
  - `FlushSem`: 刷新信号量类

#### ScreenDeviceProxy (screen_device_proxy.h/cpp)
- **功能**: 屏幕设备代理，提供统一的屏幕操作接口
- **设计模式**: 代理模式 + 单例模式
- **核心功能**:
  - 硬件加速支持
    - `HardwareFill()`: 硬件填充
    - `HardwareBlend()`: 硬件混合
    - `HardwareTransform()`: 硬件变换
  - 缓冲区管理
    - 帧缓冲区管理
    - 动画缓冲区管理
    - 位图缓冲区管理
  - 屏幕操作
    - `Flush()`: 刷新屏幕
    - `SnapShot()`: 屏幕截图
    - `SetScreenSize()`: 设置屏幕尺寸

### 4. 平台相关实现

#### OHOSInputDevice (ohos/ohos_input_device.h/cpp)
- **功能**: OHOS平台特定的输入设备实现
- **继承关系**: 继承自 `PointerInputDevice`
- **平台特性**:
  - 与OHOS窗口管理器集成
  - 通过 `IWindowsManager` 获取事件数据
  - 受 `ENABLE_WINDOW` 宏控制

## 技术特点

### 1. 设计模式应用
- **单例模式**: FocusManager, GlobalDragManager, ScreenDeviceProxy
- **观察者模式**: GlobalDragManager的监听器机制
- **模板方法模式**: InputDevice的事件处理流程
- **代理模式**: ScreenDeviceProxy屏蔽底层设备差异

### 2. 跨平台支持
- 通过宏定义控制平台特性
- 抽象接口屏蔽平台差异
- 平台相关代码独立组织

### 3. 性能优化
- 硬件加速支持
- 事件缓存和批处理
- 内存池管理
- 异步处理机制

### 4. 扩展性设计
- 插件化的设备支持
- 可配置的参数设置
- 模块化的组件结构

## 使用示例

### 注册全局拖拽监听器
```cpp
// 实现监听器接口
class MyDragListener : public GlobalDragListener {
public:
    void OnGlobalDragStart(const DragEvent& event) override {
        // 处理拖拽开始
    }

    void OnGlobalDrag(const DragEvent& event) override {
        // 处理拖拽过程
    }

    void OnGlobalDragEnd(const DragEvent& event) override {
        // 处理拖拽结束
    }
};

// 注册监听器
MyDragListener listener;
GlobalDragManager::GetInstance().RegisterListener(view, &listener, priority);
```

### 请求焦点
```cpp
// 请求焦点
UIView* view = GetMyView();
FocusManager::GetInstance().RequestFocus(view);

// 清除焦点
FocusManager::GetInstance().ClearFocus();
```

### 屏幕操作
```cpp
// 获取屏幕代理
ScreenDeviceProxy* proxy = ScreenDeviceProxy::GetInstance();

// 设置屏幕尺寸
proxy->SetScreenSize(800, 600);

// 刷新屏幕
proxy->Flush();
```

## 配置选项

### 编译宏定义
- `ENABLE_ROTATE_INPUT`: 启用旋转输入支持
- `USE_VIRTUAL_DEVICE`: 启用虚拟设备支持
- `ENABLE_WINDOW`: 启用窗口管理支持

### 可调参数
- `ROTATE_INPUT_THRESHOLD`: 旋转输入阈值
- `ROTATE_END_ZERO_COUNT`: 旋转结束零计数
- 屏幕分辨率配置

## 依赖关系

### 外部依赖
- `gfx_utils`: 图形工具库
- `components`: UI组件库
- `events`: 事件系统
- `graphic_config.h`: 图形配置

### 内部依赖
- 各输入设备类之间的协作
- 管理器类的单例依赖
- 平台抽象层的接口依赖

## 注意事项

1. **线程安全**: 大部分管理器类都是单例，需要注意多线程访问
2. **内存管理**: 注意监听器的生命周期管理，避免悬空指针
3. **平台兼容**: 使用宏定义确保跨平台兼容性
4. **性能考虑**: 频繁的事件处理需要优化性能
5. **资源清理**: 及时注销监听器和释放资源

## 扩展指南

### 添加新的输入设备
1. 继承 `InputDevice` 基类
2. 实现 `Read()` 和 `DispatchEvent()` 方法
3. 添加设备特定的数据结构
4. 更新设备管理器

### 添加新的管理器
1. 采用单例模式设计
2. 提供注册/注销机制
3. 实现事件分发逻辑
4. 考虑线程安全问题

这个模块是整个UI框架的基础设施，为上层提供了稳定可靠的设备抽象层，是实现跨平台UI框架的关键组件。