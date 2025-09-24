# 声明式动画配置系统

## 概述

声明式动画配置系统是基于cJSON的动画配置解决方案，允许开发者通过结构化的JSON数据定义动画参数，避免直接编写繁琐的动画控制代码。该系统提供了类似于Android XML动画或Qt QML动画的声明式配置方式。

## 特性

- **声明式配置**：通过JSON配置文件定义动画参数
- **多种动画类型**：支持位移、缩放、旋转、透明度等属性动画
- **动画组支持**：支持并行和顺序动画组合
- **丰富的缓动函数**：内置多种缓动效果
- **预设动画**：提供常用动画预设，快速应用
- **完善的错误处理**：详细的错误信息和异常处理
- **统一的API接口**：简洁易用的管理接口

## 系统架构

```
声明式动画配置系统
├── AnimationConfig          # 动画配置数据结构
├── AnimationJsonParser      # JSON解析器
└── AnimationFactory         # 动画工厂和管理器
```

## 核心组件

### 1. AnimationConfig
定义动画配置的数据结构，包括：
- 动画属性（位置、大小、透明度等）
- 时间参数（持续时间、延迟）
- 缓动函数
- 重复模式

### 2. AnimationJsonParser
负责解析JSON配置文件，将JSON数据转换为AnimationConfig对象。

### 3. AnimationFactory
根据配置创建PropertyAnimator实例，处理不同类型的动画属性。

### 4. AnimationFactory（扩展功能）
除了创建动画器外，还提供统一的动画管理接口：
- 配置加载（从字符串或文件）
- 动画创建和管理
- 动画控制（启动、暂停、恢复、停止）

## JSON配置格式

系统使用扁平化JSON格式，将所有动画属性放在同一层级，配置简洁直观：

```json
{
  "animations": [
    {
      "name": "slide_right",
      "property": "x",
      "from": 0,
      "to": 300,
      "duration": 2000,
      "delay": 500,
      "easingtype": "ease_in_out",
      "repeatmode": "none",
      "repeatcount": 1
    }
  ]
}
```

#### 扁平化格式字段说明

| 字段名 | 类型 | 必填 | 默认值 | 说明 |
|--------|------|------|--------|----- |
| `name` | string | 是 | - | 动画名称，用作唯一标识符 |
| `property` | string | 是 | - | 动画属性（x, y, opacity, scale等） |
| `from` | number | 是 | - | 动画起始值 |
| `to` | number | 是 | - | 动画结束值 |
| `duration` | number | 否 | 300 | 动画持续时间（毫秒） |
| `delay` | number | 否 | 0 | 动画延迟时间（毫秒） |
| `easingtype` | string | 否 | "linear" | 缓动函数类型 |
| `repeatmode` | string | 否 | "none" | 重复模式（none/restart/reverse） |
| `repeatcount` | number | 否 | 1 | 重复次数 |

### 预设动画配置

```json
{
  "presets": {
    "fade_in": {
      "name": "fade_in",
      "property": "opacity",
      "from": 0,
      "to": 255,
      "duration": 1000,
      "easingtype": "ease_in",
      "repeatmode": "none",
      "repeatcount": 1
    },
    "slide_right": {
      "name": "slide_right",
      "property": "x",
      "from": 0,
      "to": 300,
      "duration": 800,
      "easingtype": "ease_out",
      "repeatmode": "none",
      "repeatcount": 1
    },
    "bounce_scale": {
      "name": "bounce_scale",
      "property": "scale_x",
      "from": 1.0,
      "to": 1.2,
      "duration": 600,
      "easingtype": "bounce_out",
      "repeatmode": "reverse",
      "repeatcount": 2
    }
  }
}
```

## 支持的属性类型

| 属性名 | 描述 | 数值范围 |
|--------|------|----------|
| `x` | X坐标位置 | 任意整数 |
| `y` | Y坐标位置 | 任意整数 |
| `width` | 宽度 | 正整数 |
| `height` | 高度 | 正整数 |
| `opacity` | 透明度 | 0-255 |
| `rotation` | 旋转角度 | 0-360 |
| `scale_x` | X轴缩放 | 0.0-10.0 |
| `scale_y` | Y轴缩放 | 0.0-10.0 |

## 支持的缓动函数

| 缓动类型 | 描述 |
|----------|------|
| `linear` | 线性变化 |
| `ease_in` | 缓慢开始 |
| `ease_out` | 缓慢结束 |
| `ease_in_out` | 缓慢开始和结束 |
| `bounce_in` | 弹跳进入 |
| `bounce_out` | 弹跳退出 |
| `elastic_in` | 弹性进入 |
| `elastic_out` | 弹性退出 |

## 重复模式

| 模式 | 描述 | 说明 |
|------|------|------|
| `none` | 不重复 | 动画执行一次后停止（默认） |
| `restart` | 重新开始 | 动画重复执行，每次都从起始状态开始 |
| `reverse` | 反向重复 | 动画来回执行，正向和反向交替进行 |

## 使用示例

### 1. 基本使用（扁平化格式）

```cpp
#include "animator/animation_factory.h"

// 获取工厂实例
AnimationFactory& factory = AnimationFactory::GetInstance();

// 加载扁平化JSON配置
const char* jsonConfig = R"({
    "animations": [
        {
            "name": "slide_animation",
            "property": "x",
            "from": 0,
            "to": 200,
            "duration": 1000,
            "easingtype": "ease_out",
            "repeatmode": "none",
            "repeatcount": 1
        }
    ]
})";

if (factory.LoadAnimationsFromString(jsonConfig)) {
    // 创建并启动动画
    if (factory.StartAnimation("slide_animation", myView)) {
        // 动画启动成功
    }
}
```

### 2. 从文件加载配置

```cpp
// 从文件加载配置
if (factory.LoadAnimationsFromFile("animations.json")) {
    PropertyAnimator* animator = manager.CreateAnimator("my_animation");
    // ... 使用动画器
}
```

### 3. 动画控制

```cpp
// 启动动画
manager.StartAnimation("animation_name");

// 暂停动画
manager.PauseAnimation("animation_name");

// 恢复动画
manager.ResumeAnimation("animation_name");

// 停止动画
manager.StopAnimation("animation_name");
```

### 4. 使用预设动画

```cpp
// 从预设创建动画
PropertyAnimator* fadeAnimator = manager.CreateAnimatorFromPreset("fade_in");
if (fadeAnimator) {
    fadeAnimator->SetTarget(myView);
    fadeAnimator->Start();
}
```

## 编译和测试

### 依赖要求

- C++11 编译器
- cJSON 库
- gtest 库（用于单元测试）

### 编译步骤

1. 安装依赖：
```bash
# Ubuntu/Debian
sudo apt-get install libcjson-dev libgtest-dev

# CentOS/RHEL
sudo yum install cjson-devel gtest-devel
```

2. 编译项目：
```bash
# 编译所有组件
./test/build_declarative_animation.sh all

# 仅编译库
./test/build_declarative_animation.sh lib

# 编译并运行示例
./test/build_declarative_animation.sh example
```

### 运行测试

```bash
# 运行单元测试
./test/build_declarative_animation.sh test

# 运行示例程序
./test/build_declarative_animation.sh run
```

## 错误处理

系统提供完善的错误处理机制：

```cpp
// 检查加载结果
if (!manager.LoadFromString(jsonConfig)) {
    std::cout << "加载失败" << std::endl;
}

// 检查动画创建结果
PropertyAnimator* animator = manager.CreateAnimator("animation_name");
if (!animator) {
    std::cout << "创建动画失败" << std::endl;
}
```

## 性能考虑

- JSON解析在配置加载时进行，运行时性能不受影响
- 动画器对象复用，减少内存分配
- 支持动画预设，避免重复配置解析
- 提供清理接口，及时释放资源

## 最佳实践

1. **配置文件组织**：将相关动画配置组织在同一文件中
2. **预设使用**：为常用动画创建预设，提高复用性
3. **错误处理**：始终检查加载和创建结果
4. **资源管理**：及时清理不需要的配置和动画器
5. **性能优化**：避免频繁加载配置，考虑配置缓存

## 扩展开发

### 添加新的动画属性

1. 在 `AnimationProperty` 枚举中添加新属性
2. 在 `StringToAnimationProperty` 函数中添加字符串映射
3. 在 `AnimationFactory` 中实现属性设置逻辑

### 添加新的缓动函数

1. 在 `EasingType` 枚举中添加新类型
2. 在 `StringToEasingType` 函数中添加字符串映射
3. 在插值器中实现对应的缓动算法

## 常见问题

**Q: JSON配置文件格式错误怎么办？**
A: 系统会返回详细的错误信息，包括错误位置和原因。

**Q: 如何调试动画效果？**
A: 可以通过调整duration和easing参数来观察效果变化。

**Q: 动画性能如何优化？**
A: 避免同时运行过多动画，合理使用动画组，及时停止不需要的动画。

**Q: 支持自定义缓动函数吗？**
A: 当前版本支持内置缓动函数，自定义缓动函数需要扩展EasingType枚举。

## 版本历史

- **v1.0.0**: 初始版本，支持基本属性动画配置
- 支持动画组和预设动画
- 完善的错误处理和测试用例

## 贡献指南

欢迎提交问题报告和功能请求。在提交代码前，请确保：

1. 代码符合项目编码规范
2. 添加相应的单元测试
3. 更新相关文档
4. 通过所有现有测试

## 许可证

本项目采用 Apache License 2.0 许可证。详见 LICENSE 文件。