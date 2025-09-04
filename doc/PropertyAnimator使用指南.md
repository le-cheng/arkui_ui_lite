# PropertyAnimator 属性动画系统使用指南

## 概述

PropertyAnimator 是基于 OpenHarmony UI Lite 框架开发的属性动画系统，提供了丰富的动画功能，包括单个属性动画、视图属性动画和动画组合等。

## 系统架构

### 核心组件

1. **PropertyAnimator<T>** - 泛型属性动画器
   - 支持任意类型的属性动画
   - 提供插值器和回调机制
   - 继承自 Animator 基类

2. **ViewPropertyAnimator** - 视图属性动画器
   - 专门用于 UIView 属性动画
   - 支持透明度、位移、缩放等常用属性
   - 提供链式调用接口

3. **AnimationGroup** - 动画组合系统
   - **ParallelAnimationGroup** - 并行动画组
   - **SequentialAnimationGroup** - 顺序动画组
   - 支持嵌套组合

4. **插值器系统**
   - **IntEvaluator** - 整数插值器
   - **FloatEvaluator** - 浮点数插值器
   - 支持自定义插值器

## 快速开始

### 1. 基本属性动画

```cpp
#include "animator/property_animator.h"

// 创建一个整数属性动画
PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>();
animator->SetStartValue(0);
animator->SetEndValue(255);
animator->SetDuration(1000); // 1秒
animator->Start();
```

### 2. 视图属性动画

```cpp
#include "animator/view_property_animator.h"

// 获取视图的属性动画器
UIView* view = new UILabel();
ViewPropertyAnimator* viewAnimator = view->Animate();

// 透明度动画
viewAnimator->Alpha(255, 100, 1000)->Start();

// 位移动画
viewAnimator->TranslationX(0, 100, 1000)->Start();

// 缩放动画
viewAnimator->ScaleX(1.0f, 2.0f, 1000)->Start();
```

### 3. 动画组合

```cpp
#include "animator/animation_group.h"

// 并行动画组
ParallelAnimationGroup* parallelGroup = new ParallelAnimationGroup();
parallelGroup->AddAnimation(alphaAnimator);
parallelGroup->AddAnimation(scaleAnimator);
parallelGroup->Start();

// 顺序动画组
SequentialAnimationGroup* sequentialGroup = new SequentialAnimationGroup();
sequentialGroup->AddAnimation(moveAnimator);
sequentialGroup->AddAnimation(fadeAnimator);
sequentialGroup->Start();
```

## 详细API文档

### PropertyAnimator<T> 类

#### 构造函数
```cpp
PropertyAnimator();
PropertyAnimator(T startValue, T endValue, uint16_t duration);
```

#### 主要方法

| 方法 | 描述 | 参数 |
|------|------|------|
| `SetStartValue(T value)` | 设置起始值 | value: 动画起始值 |
| `SetEndValue(T value)` | 设置结束值 | value: 动画结束值 |
| `SetDuration(uint16_t duration)` | 设置动画时长 | duration: 毫秒 |
| `SetEvaluator(Evaluator<T>* evaluator)` | 设置插值器 | evaluator: 插值器实例 |
| `SetPropertyAnimatorCallback(PropertyAnimatorCallback<T>* callback)` | 设置回调 | callback: 回调实例 |
| `Start()` | 开始动画 | 无 |
| `Stop()` | 停止动画 | 无 |
| `Pause()` | 暂停动画 | 无 |
| `Resume()` | 恢复动画 | 无 |

### ViewPropertyAnimator 类

#### 主要方法

| 方法 | 描述 | 参数 | 返回值 |
|------|------|------|--------|
| `Alpha(int16_t from, int16_t to, uint16_t duration)` | 透明度动画 | from: 起始透明度<br>to: 结束透明度<br>duration: 时长 | PropertyAnimator<int16_t>* |
| `TranslationX(int16_t from, int16_t to, uint16_t duration)` | X轴位移动画 | from: 起始位置<br>to: 结束位置<br>duration: 时长 | PropertyAnimator<int16_t>* |
| `TranslationY(int16_t from, int16_t to, uint16_t duration)` | Y轴位移动画 | from: 起始位置<br>to: 结束位置<br>duration: 时长 | PropertyAnimator<int16_t>* |
| `ScaleX(float from, float to, uint16_t duration)` | X轴缩放动画 | from: 起始缩放<br>to: 结束缩放<br>duration: 时长 | PropertyAnimator<float>* |
| `ScaleY(float from, float to, uint16_t duration)` | Y轴缩放动画 | from: 起始缩放<br>to: 结束缩放<br>duration: 时长 | PropertyAnimator<float>* |
| `Rotation(float from, float to, uint16_t duration)` | 旋转动画 | from: 起始角度<br>to: 结束角度<br>duration: 时长 | PropertyAnimator<float>* |

### AnimationGroup 类

#### ParallelAnimationGroup

```cpp
// 创建并行动画组
ParallelAnimationGroup* group = new ParallelAnimationGroup();

// 添加动画
group->AddAnimation(animator1);
group->AddAnimation(animator2);

// 设置回调
group->SetAnimationGroupCallback(callback);

// 开始动画
group->Start();
```

#### SequentialAnimationGroup

```cpp
// 创建顺序动画组
SequentialAnimationGroup* group = new SequentialAnimationGroup();

// 添加动画（按顺序执行）
group->AddAnimation(animator1);
group->AddAnimation(animator2);

// 开始动画
group->Start();
```

## 回调接口

### PropertyAnimatorCallback<T>

```cpp
class MyAnimatorCallback : public PropertyAnimatorCallback<int16_t> {
public:
    void OnUpdate(UIView* view, float fraction) override {
        // 动画更新时调用
        // fraction: 动画进度 (0.0 - 1.0)
    }
    
    void OnStart(UIView* view) override {
        // 动画开始时调用
    }
    
    void OnStop(UIView* view) override {
        // 动画停止时调用
    }
};
```

### AnimationGroupCallback

```cpp
class MyGroupCallback : public AnimationGroupCallback {
public:
    void OnGroupStart() override {
        // 动画组开始时调用
    }
    
    void OnGroupEnd() override {
        // 动画组结束时调用
    }
    
    void OnChildStart(Animator* animator) override {
        // 子动画开始时调用
    }
    
    void OnChildEnd(Animator* animator) override {
        // 子动画结束时调用
    }
};
```

## 使用示例

### 示例1：淡入淡出效果

```cpp
void CreateFadeInOutAnimation(UIView* view) {
    ViewPropertyAnimator* animator = view->Animate();
    
    // 淡出
    PropertyAnimator<int16_t>* fadeOut = animator->Alpha(255, 0, 500);
    
    // 淡入
    PropertyAnimator<int16_t>* fadeIn = animator->Alpha(0, 255, 500);
    
    // 创建顺序动画组
    SequentialAnimationGroup* sequence = new SequentialAnimationGroup();
    sequence->AddAnimation(fadeOut);
    sequence->AddAnimation(fadeIn);
    sequence->Start();
}
```

### 示例2：复合动画效果

```cpp
void CreateComplexAnimation(UIView* view) {
    ViewPropertyAnimator* animator = view->Animate();
    
    // 同时进行透明度、缩放和旋转动画
    PropertyAnimator<int16_t>* alpha = animator->Alpha(255, 100, 1000);
    PropertyAnimator<float>* scale = animator->ScaleX(1.0f, 1.5f, 1000);
    PropertyAnimator<float>* rotation = animator->Rotation(0.0f, 360.0f, 1000);
    
    // 创建并行动画组
    ParallelAnimationGroup* parallel = new ParallelAnimationGroup();
    parallel->AddAnimation(alpha);
    parallel->AddAnimation(scale);
    parallel->AddAnimation(rotation);
    parallel->Start();
}
```

### 示例3：自定义插值器

```cpp
class CustomEvaluator : public Evaluator<float> {
public:
    float Evaluate(float fraction, float startValue, float endValue) override {
        // 自定义插值逻辑（例如：弹性效果）
        float t = fraction;
        float b = startValue;
        float c = endValue - startValue;
        float d = 1.0f;
        
        if (t < (1/2.75f)) {
            return c*(7.5625f*t*t) + b;
        } else if (t < (2/2.75f)) {
            float postFix = t-=(1.5f/2.75f);
            return c*(7.5625f*(postFix)*t + 0.75f) + b;
        } else if (t < (2.5/2.75)) {
            float postFix = t-=(2.25f/2.75f);
            return c*(7.5625f*(postFix)*t + 0.9375f) + b;
        } else {
            float postFix = t-=(2.625f/2.75f);
            return c*(7.5625f*(postFix)*t + 0.984375f) + b;
        }
    }
};

void CreateBounceAnimation(UIView* view) {
    PropertyAnimator<float>* animator = new PropertyAnimator<float>();
    animator->SetStartValue(0.0f);
    animator->SetEndValue(100.0f);
    animator->SetDuration(1000);
    animator->SetEvaluator(new CustomEvaluator());
    animator->Start();
}
```

## 注意事项

1. **内存管理**：使用完动画器后需要手动释放内存
2. **线程安全**：动画器不是线程安全的，请在主线程中使用
3. **性能考虑**：避免同时运行过多动画，可能影响性能
4. **生命周期**：确保动画目标视图在动画期间有效

## 编译和测试

### 编译

```bash
cd tools/qt/simulator
./run.sh
```

### 运行测试

编译成功后，运行生成的测试程序，可以看到各种动画效果的演示。

## 故障排除

### 常见问题

1. **编译错误**：检查头文件包含路径是否正确
2. **动画不执行**：确认调用了 Start() 方法
3. **内存泄漏**：确保正确释放动画器和回调对象
4. **动画卡顿**：检查是否在回调中执行了耗时操作

### 调试技巧

1. 使用回调函数监控动画状态
2. 检查动画参数设置是否正确
3. 确认目标视图状态正常

## 扩展开发

### 添加新的属性动画

1. 在 ViewPropertyAnimator 中添加新方法
2. 实现对应的属性设置逻辑
3. 添加相应的测试用例

### 自定义动画组

1. 继承 AnimationGroup 基类
2. 实现自定义的动画执行逻辑
3. 重写必要的虚函数

---

*本文档基于 OpenHarmony UI Lite 框架编写，版本信息请参考项目根目录的版本文件。*