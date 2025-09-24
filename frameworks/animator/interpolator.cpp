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

#include "animator/Interpolator.h"
#include "gfx_utils/graphic_math.h"
#include <string>

namespace OHOS {

Interpolator::Interpolator() : easingType_(EasingType::LINEAR), bezierParams_(0.0f, 0.0f, 1.0f, 1.0f) {}

Interpolator::Interpolator(EasingType easingType) : easingType_(easingType), bezierParams_(0.0f, 0.0f, 1.0f, 1.0f) {}

Interpolator::Interpolator(const BezierParams& bezierParams)
    : easingType_(EasingType::BEZIER_CUSTOM), bezierParams_(bezierParams)
{
}

void Interpolator::SetEasingType(EasingType easingType)
{
    easingType_ = easingType;
}

void Interpolator::SetBezierParams(const BezierParams& bezierParams)
{
    bezierParams_ = bezierParams;
    easingType_ = EasingType::BEZIER_CUSTOM;
}

void Interpolator::SetBackOvershoot(double overshoot)
{
    EasingEquation::SetBackOvershoot(overshoot);
}

int16_t Interpolator::Interpolate(int16_t startPos, int16_t endPos, uint16_t curTime, uint16_t durationTime)
{
    // 处理贝塞尔曲线类型（包括自定义和预设）
    if (easingType_ == EasingType::BEZIER_CUSTOM || 
        easingType_ == EasingType::BEZIER_EASE_IN_OUT || 
        easingType_ == EasingType::BEZIER_BOUNCE) {
        
        if (durationTime == 0) {
            return endPos;
        }

        float normalizedTime = static_cast<float>(curTime) / static_cast<float>(durationTime);
        if (normalizedTime >= 1.0f) {
            return endPos;
        }

        float x1, y1, x2, y2;
        
        // 根据类型设置贝塞尔曲线参数
        if (easingType_ == EasingType::BEZIER_EASE_IN_OUT) {
            // 预设的ease-in-out贝塞尔曲线参数
            x1 = 0.42f; y1 = 0.0f; x2 = 0.58f; y2 = 1.0f;
        } else if (easingType_ == EasingType::BEZIER_BOUNCE) {
            // 预设的bounce贝塞尔曲线参数
            x1 = 0.68f; y1 = -0.55f; x2 = 0.265f; y2 = 1.55f;
        } else {
            // 自定义贝塞尔曲线参数
            x1 = bezierParams_.x1; y1 = bezierParams_.y1;
            x2 = bezierParams_.x2; y2 = bezierParams_.y2;
        }

        float progress = Interpolation::GetBezierY(normalizedTime, x1, y1, x2, y2);
        return static_cast<int16_t>(startPos + progress * (endPos - startPos));
    }

    // 使用标准缓动函数
    EasingFunc easingFunc = GetEasingFunction();
    if (easingFunc != nullptr) {
        return easingFunc(startPos, endPos, curTime, durationTime);
    }

    // 默认线性插值
    return EasingEquation::LinearEaseNone(startPos, endPos, curTime, durationTime);
}

float Interpolator::InterpolateNormalized(float startValue, float endValue, float normalizedTime)
{
    if (normalizedTime <= 0.0f) {
        return startValue;
    }
    if (normalizedTime >= 1.0f) {
        return endValue;
    }

    // 处理贝塞尔曲线类型（包括自定义和预设）
    if (easingType_ == EasingType::BEZIER_CUSTOM || 
        easingType_ == EasingType::BEZIER_EASE_IN_OUT || 
        easingType_ == EasingType::BEZIER_BOUNCE) {
        
        float x1, y1, x2, y2;
        
        // 根据类型设置贝塞尔曲线参数
        if (easingType_ == EasingType::BEZIER_EASE_IN_OUT) {
            // 预设的ease-in-out贝塞尔曲线参数
            x1 = 0.42f; y1 = 0.0f; x2 = 0.58f; y2 = 1.0f;
        } else if (easingType_ == EasingType::BEZIER_BOUNCE) {
            // 预设的bounce贝塞尔曲线参数
            x1 = 0.68f; y1 = -0.55f; x2 = 0.265f; y2 = 1.55f;
        } else {
            // 自定义贝塞尔曲线参数
            x1 = bezierParams_.x1; y1 = bezierParams_.y1;
            x2 = bezierParams_.x2; y2 = bezierParams_.y2;
        }
        
        float progress = Interpolation::GetBezierY(normalizedTime, x1, y1, x2, y2);
        return startValue + progress * (endValue - startValue);
    }

    // 将归一化时间转换为整数时间用于现有的缓动函数
    const uint16_t DURATION_SCALE = 1000;
    uint16_t curTime = static_cast<uint16_t>(normalizedTime * DURATION_SCALE);
    uint16_t durationTime = DURATION_SCALE;

    // 将浮点值转换为int16_t进行计算
    const float VALUE_SCALE = 1000.0f;
    int16_t startPos = static_cast<int16_t>(startValue * VALUE_SCALE);
    int16_t endPos = static_cast<int16_t>(endValue * VALUE_SCALE);

    int16_t result = Interpolate(startPos, endPos, curTime, durationTime);
    return static_cast<float>(result) / VALUE_SCALE;
}

int16_t Interpolator::BezierInterpolate(int16_t t, int16_t u0, int16_t u1, int16_t u2, int16_t u3)
{
    return Interpolation::GetBezierInterpolation(t, u0, u1, u2, u3);
}

float Interpolator::BezierInterpolate(float t, float u0, float u1, float u2, float u3)
{
    return Interpolation::GetBezierInterpolation(t, u0, u1, u2, u3);
}

float Interpolator::BezierInterpolate2D(float x, float x1, float y1, float x2, float y2)
{
    return Interpolation::GetBezierY(x, x1, y1, x2, y2);
}

Interpolator* Interpolator::Create(EasingType easingType)
{
    return new Interpolator(easingType);
}

Interpolator* Interpolator::Create(const BezierParams& bezierParams)
{
    return new Interpolator(bezierParams);
}

EasingFunc Interpolator::GetEasingFunction() const
{
    switch (easingType_) {
        case EasingType::LINEAR:
            return EasingEquation::LinearEaseNone;
        case EasingType::QUAD_EASE_IN:
            return EasingEquation::QuadEaseIn;
        case EasingType::QUAD_EASE_OUT:
            return EasingEquation::QuadEaseOut;
        case EasingType::QUAD_EASE_IN_OUT:
            return EasingEquation::QuadEaseInOut;
        case EasingType::CUBIC_EASE_IN:
            return EasingEquation::CubicEaseIn;
        case EasingType::CUBIC_EASE_OUT:
            return EasingEquation::CubicEaseOut;
        case EasingType::CUBIC_EASE_IN_OUT:
            return EasingEquation::CubicEaseInOut;
        case EasingType::QUINT_EASE_IN:
            return EasingEquation::QuintEaseIn;
        case EasingType::QUINT_EASE_OUT:
            return EasingEquation::QuintEaseOut;
        case EasingType::QUINT_EASE_IN_OUT:
            return EasingEquation::QuintEaseInOut;
        case EasingType::SINE_EASE_IN:
            return EasingEquation::SineEaseIn;
        case EasingType::SINE_EASE_OUT:
            return EasingEquation::SineEaseOut;
        case EasingType::SINE_EASE_IN_OUT:
            return EasingEquation::SineEaseInOut;
        case EasingType::CIRC_EASE_IN:
            return EasingEquation::CircEaseIn;
        case EasingType::CIRC_EASE_OUT:
            return EasingEquation::CircEaseOut;
        case EasingType::CIRC_EASE_IN_OUT:
            return EasingEquation::CircEaseInOut;
        case EasingType::BACK_EASE_IN:
            return EasingEquation::BackEaseIn;
        case EasingType::BACK_EASE_OUT:
            return EasingEquation::BackEaseOut;
        case EasingType::BACK_EASE_IN_OUT:
            return EasingEquation::BackEaseInOut;
        case EasingType::BEZIER_EASE_IN_OUT:
            // 预设的ease-in-out贝塞尔曲线参数 (0.42, 0, 0.58, 1)
            return nullptr; // 使用特殊处理逻辑
        case EasingType::BEZIER_BOUNCE:
            // 预设的bounce贝塞尔曲线参数 (0.68, -0.55, 0.265, 1.55)
            return nullptr; // 使用特殊处理逻辑
        case EasingType::BEZIER_CUSTOM:
        default:
            return nullptr;
    }
}

} // namespace OHOS