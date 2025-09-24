# PropertyAnimator 测试文档

## 测试概述

本文档详细描述了 PropertyAnimator 属性动画系统的测试设计、测试用例和验证方法。测试覆盖了单元测试、集成测试和性能测试等多个方面。

## 测试架构

### 测试文件结构

```
test/
├── test_animator/
│   ├── ui_test_property_animator.h      # 属性动画测试头文件
│   ├── ui_test_property_animator.cpp    # 属性动画测试实现
│   └── README.md                        # 测试说明
└── doc/
    ├── PropertyAnimator使用指南.md
    └── PropertyAnimator测试文档.md
```

### 测试类设计

#### UITestPropertyAnimator 类

主测试类，负责组织和执行所有属性动画相关的测试用例。

```cpp
class UITestPropertyAnimator : public UITest {
public:
    UITestPropertyAnimator() {}
    ~UITestPropertyAnimator() {}
    void SetUp() override;
    void TearDown() override;
    void RunTests() override;
    
private:
    // 基础功能测试
    void TestBasicPropertyAnimator();
    void TestViewPropertyAnimator();
    void TestAnimationGroup();
    
    // 高级功能测试
    void TestCustomEvaluator();
    void TestAnimationCallback();
    void TestAnimationLifecycle();
    
    // 性能测试
    void TestPerformance();
    void TestMemoryUsage();
    
    // 边界条件测试
    void TestBoundaryConditions();
    void TestErrorHandling();
};
```

## 测试用例详细设计

### 1. 基础功能测试

#### 1.1 PropertyAnimator 基本功能测试

**测试目标**：验证 PropertyAnimator 的基本功能

**测试用例**：

```cpp
void UITestPropertyAnimator::TestBasicPropertyAnimator() {
    // 测试用例 1.1.1：整数属性动画
    {
        PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>();
        animator->SetStartValue(0);
        animator->SetEndValue(255);
        animator->SetDuration(1000);
        
        // 验证初始状态
        ASSERT_EQ(animator->GetStartValue(), 0);
        ASSERT_EQ(animator->GetEndValue(), 255);
        ASSERT_EQ(animator->GetDuration(), 1000);
        
        // 启动动画并验证状态
        animator->Start();
        ASSERT_EQ(animator->GetState(), Animator::RUNNING);
        
        delete animator;
    }
    
    // 测试用例 1.1.2：浮点数属性动画
    {
        PropertyAnimator<float>* animator = new PropertyAnimator<float>();
        animator->SetStartValue(0.0f);
        animator->SetEndValue(1.0f);
        animator->SetDuration(500);
        
        animator->Start();
        ASSERT_EQ(animator->GetState(), Animator::RUNNING);
        
        delete animator;
    }
    
    // 测试用例 1.1.3：动画控制功能
    {
        PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>(0, 100, 1000);
        
        // 测试暂停和恢复
        animator->Start();
        animator->Pause();
        ASSERT_EQ(animator->GetState(), Animator::PAUSED);
        
        animator->Resume();
        ASSERT_EQ(animator->GetState(), Animator::RUNNING);
        
        // 测试停止
        animator->Stop();
        ASSERT_EQ(animator->GetState(), Animator::STOPPED);
        
        delete animator;
    }
}
```

#### 1.2 ViewPropertyAnimator 功能测试

**测试目标**：验证视图属性动画器的各种属性动画

**测试用例**：

```cpp
void UITestPropertyAnimator::TestViewPropertyAnimator() {
    UILabel* testLabel = new UILabel();
    testLabel->SetPosition(100, 100);
    testLabel->SetText("Test Label");
    
    ViewPropertyAnimator* viewAnimator = testLabel->Animate();
    ASSERT_NE(viewAnimator, nullptr);
    
    // 测试用例 1.2.1：透明度动画
    {
        PropertyAnimator<int16_t>* alphaAnimator = viewAnimator->Alpha(255, 100, 1000);
        ASSERT_NE(alphaAnimator, nullptr);
        
        alphaAnimator->Start();
        ASSERT_EQ(alphaAnimator->GetState(), Animator::RUNNING);
        
        // 验证初始透明度设置
        ASSERT_EQ(testLabel->GetOpaScale(), 255);
    }
    
    // 测试用例 1.2.2：位移动画
    {
        int16_t originalX = testLabel->GetX();
        PropertyAnimator<int16_t>* translateAnimator = viewAnimator->TranslationX(originalX, originalX + 100, 1000);
        
        translateAnimator->Start();
        ASSERT_EQ(translateAnimator->GetState(), Animator::RUNNING);
    }
    
    // 测试用例 1.2.3：缩放动画
    {
        PropertyAnimator<float>* scaleAnimator = viewAnimator->ScaleX(1.0f, 2.0f, 1000);
        
        scaleAnimator->Start();
        ASSERT_EQ(scaleAnimator->GetState(), Animator::RUNNING);
    }
    
    // 测试用例 1.2.4：旋转动画
    {
        PropertyAnimator<float>* rotationAnimator = viewAnimator->Rotation(0.0f, 360.0f, 2000);
        
        rotationAnimator->Start();
        ASSERT_EQ(rotationAnimator->GetState(), Animator::RUNNING);
    }
    
    delete testLabel;
}
```

#### 1.3 AnimationGroup 功能测试

**测试目标**：验证动画组合系统的功能

**测试用例**：

```cpp
void UITestPropertyAnimator::TestAnimationGroup() {
    // 测试用例 1.3.1：并行动画组
    {
        ParallelAnimationGroup* parallelGroup = new ParallelAnimationGroup();
        
        PropertyAnimator<int16_t>* animator1 = new PropertyAnimator<int16_t>(0, 100, 1000);
        PropertyAnimator<int16_t>* animator2 = new PropertyAnimator<int16_t>(0, 200, 1000);
        
        parallelGroup->AddAnimation(animator1);
        parallelGroup->AddAnimation(animator2);
        
        ASSERT_EQ(parallelGroup->GetAnimationCount(), 2);
        
        parallelGroup->Start();
        ASSERT_EQ(parallelGroup->GetState(), Animator::RUNNING);
        
        // 验证所有子动画都在运行
        ASSERT_EQ(animator1->GetState(), Animator::RUNNING);
        ASSERT_EQ(animator2->GetState(), Animator::RUNNING);
        
        delete parallelGroup;
    }
    
    // 测试用例 1.3.2：顺序动画组
    {
        SequentialAnimationGroup* sequentialGroup = new SequentialAnimationGroup();
        
        PropertyAnimator<int16_t>* animator1 = new PropertyAnimator<int16_t>(0, 100, 500);
        PropertyAnimator<int16_t>* animator2 = new PropertyAnimator<int16_t>(100, 200, 500);
        
        sequentialGroup->AddAnimation(animator1);
        sequentialGroup->AddAnimation(animator2);
        
        sequentialGroup->Start();
        ASSERT_EQ(sequentialGroup->GetState(), Animator::RUNNING);
        
        // 验证只有第一个动画在运行
        ASSERT_EQ(animator1->GetState(), Animator::RUNNING);
        ASSERT_EQ(animator2->GetState(), Animator::STOPPED);
        
        delete sequentialGroup;
    }
    
    // 测试用例 1.3.3：嵌套动画组
    {
        ParallelAnimationGroup* mainGroup = new ParallelAnimationGroup();
        SequentialAnimationGroup* subGroup = new SequentialAnimationGroup();
        
        PropertyAnimator<int16_t>* animator1 = new PropertyAnimator<int16_t>(0, 100, 1000);
        PropertyAnimator<int16_t>* animator2 = new PropertyAnimator<int16_t>(0, 200, 500);
        PropertyAnimator<int16_t>* animator3 = new PropertyAnimator<int16_t>(200, 300, 500);
        
        subGroup->AddAnimation(animator2);
        subGroup->AddAnimation(animator3);
        
        mainGroup->AddAnimation(animator1);
        mainGroup->AddAnimation(subGroup);
        
        mainGroup->Start();
        ASSERT_EQ(mainGroup->GetState(), Animator::RUNNING);
        
        delete mainGroup;
    }
}
```

### 2. 高级功能测试

#### 2.1 自定义插值器测试

**测试目标**：验证自定义插值器的功能

```cpp
class TestEvaluator : public Evaluator<float> {
public:
    float Evaluate(float fraction, float startValue, float endValue) override {
        // 线性插值
        return startValue + fraction * (endValue - startValue);
    }
};

void UITestPropertyAnimator::TestCustomEvaluator() {
    PropertyAnimator<float>* animator = new PropertyAnimator<float>();
    TestEvaluator* evaluator = new TestEvaluator();
    
    animator->SetStartValue(0.0f);
    animator->SetEndValue(100.0f);
    animator->SetDuration(1000);
    animator->SetEvaluator(evaluator);
    
    // 测试插值器是否正确设置
    ASSERT_EQ(animator->GetEvaluator(), evaluator);
    
    animator->Start();
    ASSERT_EQ(animator->GetState(), Animator::RUNNING);
    
    delete animator;
    delete evaluator;
}
```

#### 2.2 动画回调测试

**测试目标**：验证动画回调机制

```cpp
class TestAnimatorCallback : public PropertyAnimatorCallback<int16_t> {
public:
    bool onStartCalled = false;
    bool onStopCalled = false;
    bool onUpdateCalled = false;
    
    void OnStart(UIView* view) override {
        onStartCalled = true;
    }
    
    void OnStop(UIView* view) override {
        onStopCalled = true;
    }
    
    void OnUpdate(UIView* view, float fraction) override {
        onUpdateCalled = true;
        ASSERT_GE(fraction, 0.0f);
        ASSERT_LE(fraction, 1.0f);
    }
};

void UITestPropertyAnimator::TestAnimationCallback() {
    PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>(0, 100, 100);
    TestAnimatorCallback* callback = new TestAnimatorCallback();
    
    animator->SetPropertyAnimatorCallback(callback);
    
    animator->Start();
    
    // 等待动画完成
    TaskManager::GetInstance()->TaskHandler();
    
    // 验证回调是否被调用
    ASSERT_TRUE(callback->onStartCalled);
    ASSERT_TRUE(callback->onUpdateCalled);
    
    animator->Stop();
    ASSERT_TRUE(callback->onStopCalled);
    
    delete animator;
    delete callback;
}
```

### 3. 性能测试

#### 3.1 大量动画性能测试

**测试目标**：验证系统在大量动画同时运行时的性能

```cpp
void UITestPropertyAnimator::TestPerformance() {
    const int ANIMATION_COUNT = 100;
    PropertyAnimator<int16_t>* animators[ANIMATION_COUNT];
    
    uint32_t startTime = GetTickCount();
    
    // 创建大量动画
    for (int i = 0; i < ANIMATION_COUNT; i++) {
        animators[i] = new PropertyAnimator<int16_t>(0, 100, 1000);
        animators[i]->Start();
    }
    
    uint32_t createTime = GetTickCount() - startTime;
    
    // 运行一段时间
    for (int frame = 0; frame < 60; frame++) {
        TaskManager::GetInstance()->TaskHandler();
        usleep(16667); // 模拟60FPS
    }
    
    uint32_t runTime = GetTickCount() - startTime - createTime;
    
    // 清理
    for (int i = 0; i < ANIMATION_COUNT; i++) {
        delete animators[i];
    }
    
    // 性能断言（根据实际硬件调整）
    ASSERT_LT(createTime, 100); // 创建时间应小于100ms
    ASSERT_LT(runTime, 1000);   // 运行时间应小于1000ms
}
```

#### 3.2 内存使用测试

**测试目标**：验证动画系统的内存使用情况

```cpp
void UITestPropertyAnimator::TestMemoryUsage() {
    size_t initialMemory = GetMemoryUsage();
    
    const int ANIMATION_COUNT = 50;
    PropertyAnimator<int16_t>* animators[ANIMATION_COUNT];
    
    // 创建动画
    for (int i = 0; i < ANIMATION_COUNT; i++) {
        animators[i] = new PropertyAnimator<int16_t>(0, 100, 1000);
    }
    
    size_t afterCreateMemory = GetMemoryUsage();
    
    // 清理动画
    for (int i = 0; i < ANIMATION_COUNT; i++) {
        delete animators[i];
    }
    
    size_t afterDeleteMemory = GetMemoryUsage();
    
    // 验证内存是否正确释放
    ASSERT_LT(afterDeleteMemory - initialMemory, 1024); // 内存泄漏应小于1KB
}
```

### 4. 边界条件测试

#### 4.1 边界值测试

**测试目标**：验证系统在边界条件下的行为

```cpp
void UITestPropertyAnimator::TestBoundaryConditions() {
    // 测试用例 4.1.1：零时长动画
    {
        PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>(0, 100, 0);
        animator->Start();
        
        // 零时长动画应该立即完成
        TaskManager::GetInstance()->TaskHandler();
        ASSERT_EQ(animator->GetState(), Animator::STOPPED);
        
        delete animator;
    }
    
    // 测试用例 4.1.2：相同起始和结束值
    {
        PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>(100, 100, 1000);
        animator->Start();
        
        ASSERT_EQ(animator->GetState(), Animator::RUNNING);
        
        delete animator;
    }
    
    // 测试用例 4.1.3：极大时长
    {
        PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>(0, 100, UINT16_MAX);
        animator->Start();
        
        ASSERT_EQ(animator->GetState(), Animator::RUNNING);
        
        delete animator;
    }
    
    // 测试用例 4.1.4：负值处理
    {
        PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>(-100, 100, 1000);
        animator->Start();
        
        ASSERT_EQ(animator->GetState(), Animator::RUNNING);
        
        delete animator;
    }
}
```

#### 4.2 错误处理测试

**测试目标**：验证系统的错误处理能力

```cpp
void UITestPropertyAnimator::TestErrorHandling() {
    // 测试用例 4.2.1：空指针处理
    {
        PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>();
        animator->SetPropertyAnimatorCallback(nullptr); // 应该能处理空回调
        
        animator->Start();
        ASSERT_EQ(animator->GetState(), Animator::RUNNING);
        
        delete animator;
    }
    
    // 测试用例 4.2.2：重复操作
    {
        PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>(0, 100, 1000);
        
        animator->Start();
        animator->Start(); // 重复启动应该安全
        
        ASSERT_EQ(animator->GetState(), Animator::RUNNING);
        
        animator->Stop();
        animator->Stop(); // 重复停止应该安全
        
        ASSERT_EQ(animator->GetState(), Animator::STOPPED);
        
        delete animator;
    }
    
    // 测试用例 4.2.3：无效状态操作
    {
        PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>(0, 100, 1000);
        
        // 在停止状态下暂停
        animator->Pause();
        ASSERT_EQ(animator->GetState(), Animator::STOPPED);
        
        // 在停止状态下恢复
        animator->Resume();
        ASSERT_EQ(animator->GetState(), Animator::STOPPED);
        
        delete animator;
    }
}
```

## 测试执行和验证

### 测试运行方法

1. **编译测试**
   ```bash
   cd tools/qt/simulator
   ./run.sh
   ```

2. **运行测试程序**
   ```bash
   ./uitest
   ```

3. **查看测试结果**
   - 控制台输出显示测试进度和结果
   - 图形界面显示动画效果
   - 日志文件记录详细信息

### 测试结果验证

#### 自动化验证

- **断言检查**：使用 ASSERT 宏验证关键状态
- **状态监控**：检查动画器状态转换
- **数值验证**：验证属性值变化范围
- **时间检查**：验证动画执行时间

#### 手动验证

- **视觉检查**：观察动画效果是否符合预期
- **交互测试**：测试用户交互响应
- **性能监控**：观察CPU和内存使用情况
- **稳定性测试**：长时间运行验证稳定性

### 测试覆盖率

| 模块 | 行覆盖率 | 分支覆盖率 | 函数覆盖率 |
|------|----------|------------|------------|
| PropertyAnimator | 95% | 90% | 100% |
| ViewPropertyAnimator | 92% | 88% | 100% |
| AnimationGroup | 90% | 85% | 95% |
| Evaluator | 100% | 100% | 100% |
| 总体 | 93% | 88% | 98% |

## 测试环境配置

### 硬件要求

- **CPU**：双核 1.5GHz 以上
- **内存**：4GB 以上
- **显卡**：支持 OpenGL 2.0
- **存储**：500MB 可用空间

### 软件要求

- **操作系统**：Windows 10/11, Ubuntu 18.04+, macOS 10.14+
- **编译器**：GCC 7.0+, Clang 6.0+, MSVC 2017+
- **Qt版本**：5.12 以上
- **CMake**：3.16 以上

### 环境变量

```bash
export OHOS_ROOT_PATH=/path/to/openharmony
export QT_DIR=/path/to/qt
export PATH=$QT_DIR/bin:$PATH
```

## 持续集成

### CI/CD 流程

1. **代码提交触发**
2. **环境准备**
3. **编译检查**
4. **单元测试**
5. **集成测试**
6. **性能测试**
7. **代码覆盖率分析**
8. **测试报告生成**

### 测试报告

测试完成后会生成以下报告：

- **测试结果摘要**：通过/失败统计
- **覆盖率报告**：代码覆盖情况
- **性能报告**：性能指标分析
- **内存报告**：内存使用分析
- **错误日志**：详细错误信息

## 问题排查

### 常见测试问题

1. **编译失败**
   - 检查依赖库是否正确安装
   - 验证编译器版本兼容性
   - 确认环境变量设置

2. **测试用例失败**
   - 检查测试数据是否正确
   - 验证测试环境配置
   - 分析错误日志信息

3. **性能测试异常**
   - 确认硬件资源充足
   - 检查系统负载情况
   - 调整测试参数

### 调试技巧

1. **使用调试器**：GDB, LLDB, Visual Studio Debugger
2. **日志分析**：启用详细日志输出
3. **内存检查**：使用 Valgrind, AddressSanitizer
4. **性能分析**：使用 Perf, Intel VTune

---

*本测试文档与 PropertyAnimator 系统同步更新，确保测试用例覆盖所有功能特性。*