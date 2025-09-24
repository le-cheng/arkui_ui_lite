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

#include "animator/property_animator.h"

#include "gfx_utils/graphic_math.h"
#include <cstdio>
#include <type_traits>

namespace OHOS {
AnimatableProperty::AnimatableProperty(UIView* view, AnimationProperty property)
    : targetView_(view), property_(property)
{
    if (targetView_ == nullptr) {
        GRAPHIC_LOGE("AnimatableProperty: target view is null");
    }
}

float AnimatableProperty::getValue() const
{
    if (!isValid()) {
        GRAPHIC_LOGE("AnimatableProperty::getValue: invalid target view");
        return 0.0f;
    }

    switch (property_) {
        case AnimationProperty::TRANSLATE_X:
            return static_cast<float>(targetView_->GetX());

        case AnimationProperty::TRANSLATE_Y:
            return static_cast<float>(targetView_->GetY());

        case AnimationProperty::WIDTH:
            return static_cast<float>(targetView_->GetWidth());

        case AnimationProperty::HEIGHT:
            return static_cast<float>(targetView_->GetHeight());

        case AnimationProperty::OPACITY:
            // UIView的透明度范围是0-255，转换为0.0-1.0
            return static_cast<float>(targetView_->GetOpaScale()) / 255.0f;

        case AnimationProperty::SCALE_X:
        case AnimationProperty::SCALE_Y:
            // UIView没有直接的缩放属性，暂时返回1.0（无缩放）
            GRAPHIC_LOGW("AnimatableProperty: SCALE properties not supported yet");
            return 1.0f;

        default:
            GRAPHIC_LOGE("AnimatableProperty::getValue: unknown property type");
            return 0.0f;
    }
}

void AnimatableProperty::setValue(float value)
{
    if (!isValid()) {
        GRAPHIC_LOGE("AnimatableProperty::setValue: invalid target view");
        return;
    }

    switch (property_) {
        case AnimationProperty::TRANSLATE_X:
            targetView_->SetX(static_cast<int16_t>(value));
            break;

        case AnimationProperty::TRANSLATE_Y:
            targetView_->SetY(static_cast<int16_t>(value));
            break;

        case AnimationProperty::WIDTH:
            if (value >= 0) {
                targetView_->SetWidth(static_cast<int16_t>(value));
            } else {
                GRAPHIC_LOGW("AnimatableProperty::setValue: width cannot be negative");
            }
            break;

        case AnimationProperty::HEIGHT:
            if (value >= 0) {
                targetView_->SetHeight(static_cast<int16_t>(value));
            } else {
                GRAPHIC_LOGW("AnimatableProperty::setValue: height cannot be negative");
            }
            break;

        case AnimationProperty::OPACITY:
            // 将0.0-1.0范围转换为0-255
            if (value >= 0.0f && value <= 1.0f) {
                uint8_t opaScale = static_cast<uint8_t>(value * 255.0f);
                targetView_->SetOpaScale(opaScale);
            } else {
                GRAPHIC_LOGW("AnimatableProperty::setValue: opacity must be between 0.0 and 1.0");
            }
            break;

        case AnimationProperty::SCALE_X:
        case AnimationProperty::SCALE_Y:
            // UIView没有直接的缩放属性，暂时不支持
            GRAPHIC_LOGW("AnimatableProperty::setValue: SCALE properties not supported yet");
            break;

        default:
            GRAPHIC_LOGE("AnimatableProperty::setValue: unknown property type");
            break;
    }
    // 参数设置成功需要Invalidate();
    targetView_->Invalidate();
}

bool AnimatableProperty::isValid() const
{
    return targetView_ != nullptr;
}

AnimationProperty AnimatableProperty::getPropertyType() const
{
    return property_;
}

UIView* AnimatableProperty::getTargetView() const
{
    return targetView_;
}

// 析构函数实现
PropertyAnimator::~PropertyAnimator()
{
    // 基类析构函数会自动处理停止逻辑
}

void PropertyAnimator::Callback(UIView* view)
{
    // 使用基类的进度计算，支持反向播放
    float progress = getProgress();

    // 计算当前值并更新属性
    float currentValue = interpolateValue(startValue_, endValue_, progress);
    printf("PropertyAnimator::Callback, progress: %f, currentValue: %f\n", progress, currentValue);
    if (property_) {
        property_->setValue(currentValue);
    }
}

float PropertyAnimator::getCurrentValue() const
{
    if (GetState() == STOP) {
        return endValue_;
    }
    if (GetState() != START) {
        return startValue_;
    }

    // 计算当前进度
    float progress = getProgress();

    // 返回插值结果
    return interpolateValue(startValue_, endValue_, progress);
}

// 插值计算实现
float PropertyAnimator::interpolateValue(const float& start, const float& end, float factor) const
{
    factor = MATH_MAX(0.0f, MATH_MIN(1.0f, factor));

    // 线性插值
    return start + (end - start) * factor;
}

// PropertyAnimator现在是具体的float类型类，不再需要模板实例化

} // namespace OHOS

