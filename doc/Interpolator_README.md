# Interpolator 插值器

## 概述

Interpolator 是一个统一的插值器类，整合了 OpenHarmony UI Lite 框架中的各种缓动函数和插值算法。它提供了简洁易用的 API，支持多种缓动效果，适用于 UI 动画、过渡效果等场景。

## 特性

- **多种缓动类型**：支持线性、二次、三次、正弦、指数、圆形、回弹等多种缓动函数
- **自定义贝塞尔曲线**：支持自定义三次贝塞尔曲线参数
- **灵活的接口**：提供多种构造方式和插值方法
- **静态工具方法**：提供静态贝塞尔插值计算方法
- **工厂模式**：支持通过工厂方法创建插值器实例
- **动态配置**：支持运行时切换缓动类型和参数

## 支持的缓动类型

### 基础缓动
- `LINEAR` - 线性插值
- `QUAD_EASE_IN` - 二次缓入
- `QUAD_EASE_OUT` - 二次缓出
- `QUAD_EASE_IN_OUT` - 二次缓入缓出
- `CUBIC_EASE_IN` - 三次缓入
- `CUBIC_EASE_OUT` - 三次缓出
- `CUBIC_EASE_IN_OUT` - 三次缓入缓出

### 高级缓动
- `SINE_EASE_IN` - 正弦缓入
- `SINE_EASE_OUT` - 正弦缓出
- `SINE_EASE_IN_OUT` - 正弦缓入缓出
- `EXPO_EASE_IN` - 指数缓入
- `EXPO_EASE_OUT` - 指数缓出
- `EXPO_EASE_IN_OUT` - 指数缓入缓出
- `CIRC_EASE_IN` - 圆形缓入
- `CIRC_EASE_OUT` - 圆形缓出
- `CIRC_EASE_IN_OUT` - 圆形缓入缓出
- `BACK_EASE_IN` - 回弹缓入
- `BACK_EASE_OUT` - 回弹缓出
- `BACK_EASE_IN_OUT` - 回弹缓入缓出

### 插值类型
- `BEZIER_INTERPOLATION` - 贝塞尔插值
- `BILINEAR_INTERPOLATION` - 双线性插值
- `NEAREST_NEIGHBOR` - 最近邻插值

## 快速开始

### 基本用法

```cpp
#include "animator/Interpolator.h"
using namespace OHOS;

// 创建线性插值器
Interpolator linearInterpolator(EasingType::LINEAR);

// 计算插值
int16_t startValue = 0;
int16_t endValue = 100;
uint16_t currentTime = 50;
uint16_t duration = 100;

int16_t result = linearInterpolator.Interpolate(startValue, endValue, currentTime, duration);
// result = 50
```

### 使用自定义贝塞尔曲线

```cpp
// 创建自定义贝塞尔曲线参数
BezierParams customCurve(0.42f, 0.0f, 0.58f, 1.0f); // ease-in-out

// 创建插值器
Interpolator bezierInterpolator(customCurve);

// 使用归一化时间插值
float result = bezierInterpolator.InterpolateNormalized(0.0f, 100.0f, 0.5f);
```

### 回弹效果

```cpp
// 创建回弹插值器
Interpolator backInterpolator(EasingType::BACK_EASE_OUT);

// 设置回弹强度
backInterpolator.SetBackOvershoot(1.7f);

// 计算插值
int16_t result = backInterpolator.Interpolate(0, 100, 80, 100);
```

## API 参考

### 构造函数

```cpp
// 默认构造函数（线性插值）
Interpolator();

// 指定缓动类型
Interpolator(EasingType easingType);

// 指定插值类型
Interpolator(InterpolationType interpolationType);

// 自定义贝塞尔曲线
Interpolator(const BezierParams& bezierParams);

// 完整参数构造
Interpolator(EasingType easingType, InterpolationType interpolationType);
```

### 核心方法

```cpp
// 基本插值计算
int16_t Interpolate(int16_t startValue, int16_t endValue, uint16_t currentTime, uint16_t duration);

// 归一化时间插值（时间范围0.0-1.0）
float InterpolateNormalized(float startValue, float endValue, float normalizedTime);

// 设置缓动类型
void SetEasingType(EasingType easingType);

// 设置插值类型
void SetInterpolationType(InterpolationType interpolationType);

// 设置贝塞尔曲线参数
void SetBezierParams(const BezierParams& bezierParams);

// 设置回弹强度
void SetBackOvershoot(float overshoot);
```

### 静态工具方法

```cpp
// int16_t 贝塞尔插值
static int16_t BezierInterpolate(int16_t t, int16_t p0, int16_t p1, int16_t p2, int16_t p3);

// float 贝塞尔插值
static float BezierInterpolate(float t, float p0, float p1, float p2, float p3);

// 2D 贝塞尔插值
static float BezierInterpolate2D(float x, float x1, float y1, float x2, float y2);
```

### 工厂方法

```cpp
// 通过缓动类型创建
static Interpolator* Create(EasingType easingType);

// 通过贝塞尔参数创建
static Interpolator* Create(const BezierParams& bezierParams);
```

## 使用场景

### 1. UI 元素动画

```cpp
// 淡入动画
Interpolator fadeIn(EasingType::CUBIC_EASE_OUT);
int16_t opacity = fadeIn.Interpolate(0, 255, currentFrame, totalFrames);
```

### 2. 位置过渡

```cpp
// 平滑移动
BezierParams smoothMove(0.25f, 0.1f, 0.25f, 1.0f);
Interpolator moveInterpolator(smoothMove);
int16_t x = moveInterpolator.Interpolate(startX, endX, elapsedTime, duration);
```

### 3. 缩放动画

```cpp
// 弹性缩放
Interpolator scaleInterpolator(EasingType::BACK_EASE_OUT);
scaleInterpolator.SetBackOvershoot(1.5f);
float scale = scaleInterpolator.InterpolateNormalized(1.0f, 1.2f, progress);
```

### 4. 颜色过渡

```cpp
// RGB 颜色插值
Interpolator colorInterpolator(EasingType::LINEAR);
uint8_t red = colorInterpolator.Interpolate(startRed, endRed, time, duration);
uint8_t green = colorInterpolator.Interpolate(startGreen, endGreen, time, duration);
uint8_t blue = colorInterpolator.Interpolate(startBlue, endBlue, time, duration);
```

## 性能考虑

1. **缓存插值器实例**：避免频繁创建和销毁插值器对象
2. **选择合适的缓动类型**：简单的线性插值性能最佳
3. **使用归一化插值**：当需要浮点精度时使用 `InterpolateNormalized`
4. **静态方法**：对于简单的贝塞尔计算，可以直接使用静态方法

## 注意事项

1. **时间参数**：确保 `currentTime` 不超过 `duration`
2. **归一化时间**：`normalizedTime` 应在 0.0 到 1.0 范围内
3. **内存管理**：使用工厂方法创建的插值器需要手动释放内存
4. **线程安全**：插值器不是线程安全的，多线程使用时需要额外同步

## 示例代码

完整的使用示例请参考 `Interpolator使用示例.cpp` 文件，其中包含了各种缓动函数的对比演示和实际应用场景。

## 依赖关系

- `easing_equation.h/cpp` - 提供基础缓动函数
- `interpolation.h/cpp` - 提供插值算法
- `gfx_utils/graphic_math.h` - 提供数学工具函数

## 版本历史

- v1.0.0 - 初始版本，整合现有缓动函数和插值算法

## 许可证

Copyright (c) 2020-2021 Huawei Device Co., Ltd.
Licensed under the Apache License, Version 2.0