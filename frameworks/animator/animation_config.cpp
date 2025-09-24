/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "animator/animation_config.h"
#include <algorithm>
#include <cctype>
#include <string>

namespace OHOS {

/**
 * @brief 将字符串转换为小写
 * @param str 输入字符串
 * @return 小写字符串
 */
static std::string ToLowerCase(const std::string& str)
{
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), [](unsigned char c) { return std::tolower(c); });
    return result;
}

AnimationProperty StringToAnimationProperty(const char* propertyStr)
{
    if (propertyStr == nullptr) {
        return AnimationProperty::UNKNOWN;
    }
    std::string lowerStr = ToLowerCase(std::string(propertyStr));

    if (lowerStr == "opacity") {
        return AnimationProperty::OPACITY;
    } else if (lowerStr == "x" || lowerStr == "translatex" || lowerStr == "translate-x") {
        return AnimationProperty::TRANSLATE_X;
    } else if (lowerStr == "y" || lowerStr == "translatey" || lowerStr == "translate-y") {
        return AnimationProperty::TRANSLATE_Y;
    } else if (lowerStr == "scale") {
        return AnimationProperty::SCALE;
    } else if (lowerStr == "scalex" || lowerStr == "scale-x" || lowerStr == "scale_x") {
        return AnimationProperty::SCALE_X;
    } else if (lowerStr == "scaley" || lowerStr == "scale-y" || lowerStr == "scale_y") {
        return AnimationProperty::SCALE_Y;
    } else if (lowerStr == "rotation" || lowerStr == "rotate") {
        return AnimationProperty::ROTATION;
    } else if (lowerStr == "width") {
        return AnimationProperty::WIDTH;
    } else if (lowerStr == "height") {
        return AnimationProperty::HEIGHT;
    }

    return AnimationProperty::UNKNOWN;
}

EasingType StringToEasingType(const char* easingStr)
{
    if (easingStr == nullptr) {
        return EasingType::LINEAR;
    }
    std::string lowerStr = ToLowerCase(std::string(easingStr));

    if (lowerStr == "linear") {
        return EasingType::LINEAR;
    } else if (lowerStr == "ease-in" || lowerStr == "easein" || lowerStr == "ease_in") {
        return EasingType::QUAD_EASE_IN;
    } else if (lowerStr == "ease-out" || lowerStr == "easeout" || lowerStr == "ease_out") {
        return EasingType::QUAD_EASE_OUT;
    } else if (lowerStr == "ease-in-out" || lowerStr == "easeinout" || lowerStr == "ease_in_out") {
        return EasingType::QUAD_EASE_IN_OUT;
    } else if (lowerStr == "bezier" || lowerStr == "cubic-bezier") {
        return EasingType::BEZIER_CUSTOM;
    } else if (lowerStr == "bounce" || lowerStr == "bounce_in") {
        return EasingType::BACK_EASE_IN; // 使用BACK作为BOUNCE的替代
    } else if (lowerStr == "bounce_out") {
        return EasingType::BACK_EASE_OUT; // 使用BACK_EASE_OUT作为BOUNCE_OUT的替代
    } else if (lowerStr == "bounce_in_out") {
        return EasingType::BACK_EASE_IN_OUT; // 使用BACK_EASE_IN_OUT作为BOUNCE_IN_OUT的替代
    } else if (lowerStr == "back") {
        return EasingType::BACK_EASE_IN;
    } else if (lowerStr == "elastic") {
        return EasingType::BACK_EASE_IN; // 使用BACK作为ELASTIC的替代
    } else if (lowerStr == "sine") {
        return EasingType::SINE_EASE_IN;
    } else if (lowerStr == "quad" || lowerStr == "quadratic") {
        return EasingType::QUAD_EASE_IN;
    } else if (lowerStr == "cubic") {
        return EasingType::CUBIC_EASE_IN;
    } else if (lowerStr == "quart" || lowerStr == "quartic") {
        return EasingType::CUBIC_EASE_IN; // 使用CUBIC作为QUART的替代
    } else if (lowerStr == "quint" || lowerStr == "quintic") {
        return EasingType::QUINT_EASE_IN;
    } else if (lowerStr == "expo" || lowerStr == "exponential") {
        return EasingType::QUINT_EASE_IN; // 使用QUINT作为EXPO的替代
    } else if (lowerStr == "circ" || lowerStr == "circular") {
        return EasingType::CIRC_EASE_IN;
    }

    return EasingType::LINEAR;
}

RepeatMode StringToRepeatMode(const char* modeStr)
{
    if (modeStr == nullptr) {
        return RepeatMode::NONE;
    }
    const std::string lowerStr = ToLowerCase(std::string(modeStr));

    if (lowerStr == "none") {
        return RepeatMode::NONE;
    } else if (lowerStr == "reverse") {
        return RepeatMode::REVERSE;
    } else if (lowerStr == "restart") {
        return RepeatMode::RESTART;
    }

    return RepeatMode::NONE;
}

} // namespace OHOS