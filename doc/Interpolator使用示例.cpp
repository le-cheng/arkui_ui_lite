/*
 * Copyright (c) 2020-2021 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * @file Interpolator使用示例.cpp
 * @brief Interpolator类的使用示例，展示各种缓动函数的用法
 */

#include "animator/Interpolator.h"
#include <iostream>
#include <vector>

using namespace OHOS;

/**
 * @brief 示例1：基本线性插值
 */
void Example1_LinearInterpolation()
{
    std::cout << "=== 示例1：线性插值 ===" << std::endl;

    // 创建线性插值器
    Interpolator linearInterpolator(EasingType::LINEAR);

    // 模拟从0到100的动画，持续时间100ms
    int16_t startPos = 0;
    int16_t endPos = 100;
    uint16_t duration = 100;

    std::cout << "时间\t位置" << std::endl;
    for (uint16_t time = 0; time <= duration; time += 20) {
        int16_t position = linearInterpolator.Interpolate(startPos, endPos, time, duration);
        std::cout << time << "\t" << position << std::endl;
    }
    std::cout << std::endl;
}

/**
 * @brief 示例2：二次缓动函数对比
 */
void Example2_QuadraticEasing()
{
    std::cout << "=== 示例2：二次缓动函数对比 ===" << std::endl;

    // 创建不同的二次缓动插值器
    Interpolator quadEaseIn(EasingType::QUAD_EASE_IN);
    Interpolator quadEaseOut(EasingType::QUAD_EASE_OUT);
    Interpolator quadEaseInOut(EasingType::QUAD_EASE_IN_OUT);

    int16_t startPos = 0;
    int16_t endPos = 100;
    uint16_t duration = 100;

    std::cout << "时间\tEaseIn\tEaseOut\tEaseInOut" << std::endl;
    for (uint16_t time = 0; time <= duration; time += 25) {
        int16_t posIn = quadEaseIn.Interpolate(startPos, endPos, time, duration);
        int16_t posOut = quadEaseOut.Interpolate(startPos, endPos, time, duration);
        int16_t posInOut = quadEaseInOut.Interpolate(startPos, endPos, time, duration);
        std::cout << time << "\t" << posIn << "\t" << posOut << "\t" << posInOut << std::endl;
    }
    std::cout << std::endl;
}

/**
 * @brief 示例3：回弹效果
 */
void Example3_BackEasing()
{
    std::cout << "=== 示例3：回弹效果 ===" << std::endl;

    // 创建回弹插值器并设置回弹强度
    Interpolator backEaseIn(EasingType::BACK_EASE_IN);
    Interpolator backEaseOut(EasingType::BACK_EASE_OUT);

    // 设置回弹强度
    backEaseIn.SetBackOvershoot(2.0);
    backEaseOut.SetBackOvershoot(2.0);

    int16_t startPos = 0;
    int16_t endPos = 100;
    uint16_t duration = 100;

    std::cout << "时间\tBackEaseIn\tBackEaseOut" << std::endl;
    for (uint16_t time = 0; time <= duration; time += 20) {
        int16_t posIn = backEaseIn.Interpolate(startPos, endPos, time, duration);
        int16_t posOut = backEaseOut.Interpolate(startPos, endPos, time, duration);
        std::cout << time << "\t" << posIn << "\t\t" << posOut << std::endl;
    }
    std::cout << std::endl;
}

/**
 * @brief 示例4：自定义贝塞尔曲线
 */
void Example4_CustomBezier()
{
    std::cout << "=== 示例4：自定义贝塞尔曲线 ===" << std::endl;

    // 创建不同的贝塞尔曲线
    BezierParams easeInOut(0.42f, 0.0f, 0.58f, 1.0f);  // 标准ease-in-out
    BezierParams bounce(0.68f, -0.55f, 0.265f, 1.55f); // 弹跳效果

    Interpolator bezierEaseInOut(easeInOut);
    Interpolator bezierBounce(bounce);

    int16_t startPos = 0;
    int16_t endPos = 100;
    uint16_t duration = 100;

    std::cout << "时间\tEaseInOut\tBounce" << std::endl;
    for (uint16_t time = 0; time <= duration; time += 20) {
        int16_t posEaseInOut = bezierEaseInOut.Interpolate(startPos, endPos, time, duration);
        int16_t posBounce = bezierBounce.Interpolate(startPos, endPos, time, duration);
        std::cout << time << "\t" << posEaseInOut << "\t\t" << posBounce << std::endl;
    }
    std::cout << std::endl;
}

/**
 * @brief 示例5：归一化时间插值
 */
void Example5_NormalizedInterpolation()
{
    std::cout << "=== 示例5：归一化时间插值 ===" << std::endl;

    Interpolator interpolator(EasingType::CUBIC_EASE_IN_OUT);

    // 使用归一化时间（0.0到1.0）
    float startValue = 10.0f;
    float endValue = 50.0f;

    std::cout << "归一化时间\t插值结果" << std::endl;
    for (int i = 0; i <= 10; i++) {
        float normalizedTime = i / 10.0f;
        float result = interpolator.InterpolateNormalized(startValue, endValue, normalizedTime);
        std::cout << normalizedTime << "\t\t" << result << std::endl;
    }
    std::cout << std::endl;
}

/**
 * @brief 示例6：静态贝塞尔插值方法
 */
void Example6_StaticBezierMethods()
{
    std::cout << "=== 示例6：静态贝塞尔插值方法 ===" << std::endl;

    // 使用int16_t版本的贝塞尔插值
    std::cout << "int16_t贝塞尔插值：" << std::endl;
    for (int16_t t = 0; t <= 1024; t += 256) {
        int16_t result = Interpolator::BezierInterpolate(t, 0, 341, 683, 1024);
        std::cout << "t=" << t << ", result=" << result << std::endl;
    }

    std::cout << "\nfloat贝塞尔插值：" << std::endl;
    for (int i = 0; i <= 4; i++) {
        float t = i / 4.0f;
        float result = Interpolator::BezierInterpolate(t, 0.0f, 0.33f, 0.67f, 1.0f);
        std::cout << "t=" << t << ", result=" << result << std::endl;
    }

    std::cout << "\n2D贝塞尔插值：" << std::endl;
    for (int i = 0; i <= 4; i++) {
        float x = i / 4.0f;
        float y = Interpolator::BezierInterpolate2D(x, 0.42f, 0.0f, 0.58f, 1.0f);
        std::cout << "x=" << x << ", y=" << y << std::endl;
    }
    std::cout << std::endl;
}

/**
 * @brief 示例7：工厂方法创建插值器
 */
void Example7_FactoryMethods()
{
    std::cout << "=== 示例7：工厂方法创建插值器 ===" << std::endl;

    // 使用工厂方法创建插值器
    Interpolator* sineInterpolator = Interpolator::Create(EasingType::SINE_EASE_IN_OUT);

    BezierParams customParams(0.25f, 0.46f, 0.45f, 0.94f);
    Interpolator* customInterpolator = Interpolator::Create(customParams);

    int16_t startPos = 0;
    int16_t endPos = 100;
    uint16_t duration = 100;

    std::cout << "时间\tSine\tCustom" << std::endl;
    for (uint16_t time = 0; time <= duration; time += 25) {
        int16_t posSine = sineInterpolator->Interpolate(startPos, endPos, time, duration);
        int16_t posCustom = customInterpolator->Interpolate(startPos, endPos, time, duration);
        std::cout << time << "\t" << posSine << "\t" << posCustom << std::endl;
    }

    // 清理内存
    delete sineInterpolator;
    delete customInterpolator;
    std::cout << std::endl;
}

/**
 * @brief 示例8：动态切换缓动类型
 */
void Example8_DynamicEasingSwitch()
{
    std::cout << "=== 示例8：动态切换缓动类型 ===" << std::endl;

    Interpolator interpolator;

    int16_t startPos = 0;
    int16_t endPos = 100;
    uint16_t duration = 100;
    uint16_t midTime = 50;

    // 前半段使用缓入
    interpolator.SetEasingType(EasingType::QUAD_EASE_IN);
    int16_t midPos = interpolator.Interpolate(startPos, endPos, midTime, duration);

    std::cout << "前半段（缓入）：时间=" << midTime << ", 位置=" << midPos << std::endl;

    // 后半段使用缓出（从中间位置开始）
    interpolator.SetEasingType(EasingType::QUAD_EASE_OUT);
    int16_t finalPos = interpolator.Interpolate(midPos, endPos, midTime, duration);

    std::cout << "后半段（缓出）：时间=" << midTime << ", 位置=" << finalPos << std::endl;
    std::cout << std::endl;
}

/**
 * @brief 示例9：实际动画场景应用
 */
void Example9_RealWorldAnimation()
{
    std::cout << "=== 示例9：实际动画场景应用 ===" << std::endl;

    // 模拟UI元素淡入动画
    std::cout << "UI元素淡入动画（透明度0-255）：" << std::endl;
    Interpolator fadeIn(EasingType::CUBIC_EASE_OUT);

    for (uint16_t frame = 0; frame <= 30; frame += 6) { // 30帧动画
        int16_t opacity = fadeIn.Interpolate(0, 255, frame, 30);
        std::cout << "帧" << frame << ": 透明度=" << opacity << std::endl;
    }

    std::cout << "\n弹性按钮点击动画（缩放0.8-1.2-1.0）：" << std::endl;
    Interpolator bounce(EasingType::BACK_EASE_OUT);
    bounce.SetBackOvershoot(1.5);

    // 模拟按钮从0.8倍缩放到1.2倍，再回到1.0倍
    for (uint16_t frame = 0; frame <= 20; frame += 4) {
        float scale = bounce.InterpolateNormalized(0.8f, 1.2f, frame / 20.0f);
        std::cout << "帧" << frame << ": 缩放=" << scale << std::endl;
    }

    std::cout << "\n页面滑动动画（位置0-300px）：" << std::endl;
    BezierParams slideParams(0.25f, 0.1f, 0.25f, 1.0f); // ease-out
    Interpolator slide(slideParams);

    for (uint16_t time = 0; time <= 500; time += 100) { // 500ms动画
        int16_t position = slide.Interpolate(0, 300, time, 500);
        std::cout << "时间" << time << "ms: 位置=" << position << "px" << std::endl;
    }
    std::cout << std::endl;
}

/**
 * @brief 主函数，运行所有示例
 */
int main()
{
    std::cout << "Interpolator使用示例" << std::endl;
    std::cout << "==================" << std::endl << std::endl;

    Example1_LinearInterpolation();
    Example2_QuadraticEasing();
    Example3_BackEasing();
    Example4_CustomBezier();
    Example5_NormalizedInterpolation();
    Example6_StaticBezierMethods();
    Example7_FactoryMethods();
    Example8_DynamicEasingSwitch();
    Example9_RealWorldAnimation();

    std::cout << "所有示例运行完成！" << std::endl;
    return 0;
}