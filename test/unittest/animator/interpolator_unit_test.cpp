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

#include <gtest/gtest.h>
#include "animator/Interpolator.h"
#include <cmath>

using namespace OHOS;
using namespace testing::ext;

namespace {
class InterpolatorTest : public testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
    
    // 辅助函数：检查值是否在预期范围内
    bool IsInRange(int16_t value, int16_t expected, int16_t tolerance = 5) {
        return std::abs(value - expected) <= tolerance;
    }
    
    bool IsInRange(float value, float expected, float tolerance = 0.01f) {
        return std::abs(value - expected) <= tolerance;
    }
};

/**
 * @tc.name: InterpolatorConstructorTest001
 * @tc.desc: Test Interpolator default constructor
 * @tc.type: FUNC
 */
TEST_F(InterpolatorTest, InterpolatorConstructorTest001)
{
    Interpolator interpolator;
    
    // 默认应该是线性插值
    int16_t result = interpolator.Interpolate(0, 100, 50, 100);
    EXPECT_EQ(result, 50); // 线性插值在中点应该是50
}

/**
 * @tc.name: InterpolatorConstructorTest002
 * @tc.desc: Test Interpolator constructor with easing type
 * @tc.type: FUNC
 */
TEST_F(InterpolatorTest, InterpolatorConstructorTest002)
{
    Interpolator interpolator(EasingType::QUAD_EASE_IN);
    
    // 二次缓入在中点应该小于线性插值
    int16_t result = interpolator.Interpolate(0, 100, 50, 100);
    EXPECT_LT(result, 50);
}

/**
 * @tc.name: InterpolatorLinearTest001
 * @tc.desc: Test linear interpolation
 * @tc.type: FUNC
 */
TEST_F(InterpolatorTest, InterpolatorLinearTest001)
{
    Interpolator interpolator(EasingType::LINEAR);
    
    // 测试边界值
    EXPECT_EQ(interpolator.Interpolate(0, 100, 0, 100), 0);
    EXPECT_EQ(interpolator.Interpolate(0, 100, 100, 100), 100);
    
    // 测试中间值
    EXPECT_EQ(interpolator.Interpolate(0, 100, 25, 100), 25);
    EXPECT_EQ(interpolator.Interpolate(0, 100, 50, 100), 50);
    EXPECT_EQ(interpolator.Interpolate(0, 100, 75, 100), 75);
}

/**
 * @tc.name: InterpolatorQuadTest001
 * @tc.desc: Test quadratic easing functions
 * @tc.type: FUNC
 */
TEST_F(InterpolatorTest, InterpolatorQuadTest001)
{
    Interpolator easeIn(EasingType::QUAD_EASE_IN);
    Interpolator easeOut(EasingType::QUAD_EASE_OUT);
    Interpolator easeInOut(EasingType::QUAD_EASE_IN_OUT);
    
    // 测试边界值
    EXPECT_EQ(easeIn.Interpolate(0, 100, 0, 100), 0);
    EXPECT_EQ(easeIn.Interpolate(0, 100, 100, 100), 100);
    
    // 测试中间值特性
    int16_t linearMid = 50;
    int16_t easeInMid = easeIn.Interpolate(0, 100, 50, 100);
    int16_t easeOutMid = easeOut.Interpolate(0, 100, 50, 100);
    
    // 缓入应该小于线性，缓出应该大于线性
    EXPECT_LT(easeInMid, linearMid);
    EXPECT_GT(easeOutMid, linearMid);
}

/**
 * @tc.name: InterpolatorCubicTest001
 * @tc.desc: Test cubic easing functions
 * @tc.type: FUNC
 */
TEST_F(InterpolatorTest, InterpolatorCubicTest001)
{
    Interpolator easeIn(EasingType::CUBIC_EASE_IN);
    Interpolator easeOut(EasingType::CUBIC_EASE_OUT);
    
    // 测试边界值
    EXPECT_EQ(easeIn.Interpolate(0, 100, 0, 100), 0);
    EXPECT_EQ(easeIn.Interpolate(0, 100, 100, 100), 100);
    
    // 三次缓入在中点应该比二次缓入更小
    Interpolator quadEaseIn(EasingType::QUAD_EASE_IN);
    int16_t cubicMid = easeIn.Interpolate(0, 100, 50, 100);
    int16_t quadMid = quadEaseIn.Interpolate(0, 100, 50, 100);
    
    EXPECT_LT(cubicMid, quadMid);
}

/**
 * @tc.name: InterpolatorBackTest001
 * @tc.desc: Test back easing functions
 * @tc.type: FUNC
 */
TEST_F(InterpolatorTest, InterpolatorBackTest001)
{
    Interpolator backEaseIn(EasingType::BACK_EASE_IN);
    Interpolator backEaseOut(EasingType::BACK_EASE_OUT);
    
    // 测试边界值
    EXPECT_EQ(backEaseIn.Interpolate(0, 100, 0, 100), 0);
    EXPECT_EQ(backEaseIn.Interpolate(0, 100, 100, 100), 100);
    
    // 回弹缓入在早期应该有负值（回弹效果）
    int16_t earlyValue = backEaseIn.Interpolate(0, 100, 10, 100);
    EXPECT_LT(earlyValue, 0); // 应该有回弹到负值
}

/**
 * @tc.name: InterpolatorBezierTest001
 * @tc.desc: Test custom Bezier interpolation
 * @tc.type: FUNC
 */
TEST_F(InterpolatorTest, InterpolatorBezierTest001)
{
    // 创建自定义贝塞尔曲线 (ease-in-out)
    BezierParams params(0.42f, 0.0f, 0.58f, 1.0f);
    Interpolator bezierInterpolator(params);
    
    // 测试边界值
    EXPECT_EQ(bezierInterpolator.Interpolate(0, 100, 0, 100), 0);
    EXPECT_EQ(bezierInterpolator.Interpolate(0, 100, 100, 100), 100);
    
    // 测试中间值
    int16_t midValue = bezierInterpolator.Interpolate(0, 100, 50, 100);
    EXPECT_TRUE(IsInRange(midValue, 50, 10)); // 应该接近50
}

/**
 * @tc.name: InterpolatorNormalizedTest001
 * @tc.desc: Test normalized interpolation
 * @tc.type: FUNC
 */
TEST_F(InterpolatorTest, InterpolatorNormalizedTest001)
{
    Interpolator interpolator(EasingType::LINEAR);
    
    // 测试边界值
    EXPECT_FLOAT_EQ(interpolator.InterpolateNormalized(0.0f, 1.0f, 0.0f), 0.0f);
    EXPECT_FLOAT_EQ(interpolator.InterpolateNormalized(0.0f, 1.0f, 1.0f), 1.0f);
    
    // 测试中间值
    EXPECT_FLOAT_EQ(interpolator.InterpolateNormalized(0.0f, 1.0f, 0.5f), 0.5f);
    
    // 测试不同范围
    EXPECT_TRUE(IsInRange(interpolator.InterpolateNormalized(10.0f, 20.0f, 0.5f), 15.0f));
}

/**
 * @tc.name: InterpolatorStaticBezierTest001
 * @tc.desc: Test static Bezier interpolation methods
 * @tc.type: FUNC
 */
TEST_F(InterpolatorTest, InterpolatorStaticBezierTest001)
{
    // 测试int16_t版本
    int16_t result1 = Interpolator::BezierInterpolate(512, 0, 341, 683, 1024); // t=0.5
    EXPECT_TRUE(result1 >= 0 && result1 <= 1024);
    
    // 测试float版本
    float result2 = Interpolator::BezierInterpolate(0.5f, 0.0f, 0.33f, 0.67f, 1.0f);
    EXPECT_TRUE(result2 >= 0.0f && result2 <= 1.0f);
    
    // 测试2D版本
    float result3 = Interpolator::BezierInterpolate2D(0.5f, 0.42f, 0.0f, 0.58f, 1.0f);
    EXPECT_TRUE(result3 >= 0.0f && result3 <= 1.0f);
}

/**
 * @tc.name: InterpolatorFactoryTest001
 * @tc.desc: Test factory methods
 * @tc.type: FUNC
 */
TEST_F(InterpolatorTest, InterpolatorFactoryTest001)
{
    // 测试通过缓动类型创建
    Interpolator* interpolator1 = Interpolator::Create(EasingType::QUAD_EASE_IN);
    EXPECT_NE(interpolator1, nullptr);
    
    int16_t result1 = interpolator1->Interpolate(0, 100, 50, 100);
    EXPECT_LT(result1, 50); // 二次缓入应该小于线性
    
    delete interpolator1;
    
    // 测试通过贝塞尔参数创建
    BezierParams params(0.25f, 0.1f, 0.25f, 1.0f);
    Interpolator* interpolator2 = Interpolator::Create(params);
    EXPECT_NE(interpolator2, nullptr);
    
    int16_t result2 = interpolator2->Interpolate(0, 100, 50, 100);
    EXPECT_TRUE(result2 >= 0 && result2 <= 100);
    
    delete interpolator2;
}

/**
 * @tc.name: InterpolatorSetterTest001
 * @tc.desc: Test setter methods
 * @tc.type: FUNC
 */
TEST_F(InterpolatorTest, InterpolatorSetterTest001)
{
    Interpolator interpolator;
    
    // 测试设置缓动类型
    interpolator.SetEasingType(EasingType::QUAD_EASE_IN);
    int16_t result1 = interpolator.Interpolate(0, 100, 50, 100);
    EXPECT_LT(result1, 50);
    
    // 测试设置贝塞尔参数
    BezierParams params(0.42f, 0.0f, 0.58f, 1.0f);
    interpolator.SetBezierParams(params);
    int16_t result2 = interpolator.Interpolate(0, 100, 50, 100);
    EXPECT_TRUE(IsInRange(result2, 50, 10));
    
    // 测试设置回弹参数
    interpolator.SetBackOvershoot(2.0);
    interpolator.SetEasingType(EasingType::BACK_EASE_IN);
    int16_t result3 = interpolator.Interpolate(0, 100, 10, 100);
    EXPECT_LT(result3, 0); // 应该有回弹效果
}

/**
 * @tc.name: InterpolatorEdgeCaseTest001
 * @tc.desc: Test edge cases
 * @tc.type: FUNC
 */
TEST_F(InterpolatorTest, InterpolatorEdgeCaseTest001)
{
    Interpolator interpolator(EasingType::LINEAR);
    
    // 测试零持续时间
    int16_t result1 = interpolator.Interpolate(0, 100, 0, 0);
    EXPECT_EQ(result1, 100); // 应该返回结束值
    
    // 测试超出时间范围
    int16_t result2 = interpolator.Interpolate(0, 100, 150, 100);
    EXPECT_EQ(result2, 100); // 应该返回结束值
    
    // 测试归一化时间边界
    float result3 = interpolator.InterpolateNormalized(0.0f, 100.0f, -0.1f);
    EXPECT_FLOAT_EQ(result3, 0.0f); // 应该返回起始值
    
    float result4 = interpolator.InterpolateNormalized(0.0f, 100.0f, 1.1f);
    EXPECT_FLOAT_EQ(result4, 100.0f); // 应该返回结束值
}

} // namespace