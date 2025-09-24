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

#ifndef UI_LITE_ANIMATION_CONFIG_H
#define UI_LITE_ANIMATION_CONFIG_H

#include "animator/interpolator.h"
#include "gfx_utils/list.h"
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace OHOS {

static inline char* SafeStringDup(const char* src) {
    if (src == nullptr || strlen(src) == 0) {
        return nullptr;
    }

    size_t len = strlen(src) + 1;
    char* dest = static_cast<char*>(malloc(len));
    if (dest == nullptr) {
        return nullptr; // 内存分配失败
    }

    memcpy(dest, src, len);
    return dest;
}

/**
 * @brief 动画属性类型枚举
 */
enum class AnimationProperty {
    OPACITY,     // 透明度
    TRANSLATE_X, // X轴平移
    TRANSLATE_Y, // Y轴平移
    SCALE,       // 缩放
    SCALE_X,     // X轴缩放
    SCALE_Y,     // Y轴缩放
    ROTATION,    // 旋转
    WIDTH,       // 宽度
    HEIGHT,      // 高度
    UNKNOWN
};

// EasingType枚举已在animator/interpolator.h中定义

/**
 * @brief 重复模式枚举
 */
enum class RepeatMode {
    NONE,    // 不重复
    RESTART, // 重新开始
    REVERSE  // 反向
};

/**
 * @brief 动画目标配置
 */
struct AnimationTarget {
    AnimationProperty property; // 动画属性
    float startValue;           // 起始值
    float endValue;             // 结束值

    AnimationTarget() : property(AnimationProperty::UNKNOWN), startValue(0.0f), endValue(0.0f) {}
};

/**
 * @brief 动画时间配置
 */
struct AnimationTiming {
    uint32_t duration;     // 持续时间(毫秒)
    uint32_t delay;        // 延迟时间(毫秒)
    bool repeat;           // 是否重复
    int32_t repeatCount;   // 重复次数(-1表示无限重复)
    RepeatMode repeatMode; // 重复模式

    AnimationTiming() : duration(300), delay(0), repeat(false), repeatCount(1), repeatMode(RepeatMode::NONE) {}
};

/**
 * @brief 缓动函数配置
 */
struct AnimationEasing {
    EasingType type;           // 缓动类型
    float overshoot;           // 回弹参数
    List<float> controlPoints; // 贝塞尔控制点

    AnimationEasing() : type(EasingType::LINEAR), overshoot(1.0f) {}
};

/**
 * @brief 单个动画配置
 */
struct AnimationConfig {
    char* id;               // 动画ID
    char* type;             // 动画类型
    AnimationTarget target; // 动画目标
    AnimationTiming timing; // 时间配置
    AnimationEasing easing; // 缓动配置

    AnimationConfig() : id(nullptr), type(nullptr) {}
    
    // 拷贝构造函数
    AnimationConfig(const AnimationConfig& other) : target(other.target), timing(other.timing), easing(other.easing) {
        id = SafeStringDup(other.id);
        type = SafeStringDup(other.type);
    }
    
    // 赋值操作符
    AnimationConfig& operator=(const AnimationConfig& other) {
        if (this != &other) {
            // 释放原有内存
            free(id);
            free(type);
            
            // 深拷贝新数据
            id = SafeStringDup(other.id);
            type = SafeStringDup(other.type);
            target = other.target;
            timing = other.timing;
            easing = other.easing;
        }
        return *this;
    }
    
    ~AnimationConfig() {
        free(id);
        free(type);
    }

};

/**
 * @brief 动画集合配置
 */
struct AnimationSet {
    char* id;               // 动画集合ID
    char* type;             // 集合类型(sequential/parallel)
    List<char*> animations; // 动画ID列表

    AnimationSet() : id(nullptr), type(nullptr) {}
    
    // 拷贝构造函数
    AnimationSet(const AnimationSet& other) {
        id = SafeStringDup(other.id);
         type = SafeStringDup(other.type);
        
        // 深拷贝animations列表
        ListNode<char*>* node = other.animations.Head();
        while (node != nullptr && node != other.animations.End()) {
            char* animId = SafeStringDup(node->data_);
            if (animId) {
                animations.PushBack(animId);
            }
            node = node->next_;
        }
    }
    
    // 赋值操作符
    AnimationSet& operator=(const AnimationSet& other) {
        if (this != &other) {
            // 释放原有内存
            free(id);
            free(type);
            ListNode<char*>* node = animations.Head();
            while (node != nullptr && node != animations.End()) {
                free(node->data_);
                node = node->next_;
            }
            animations.Clear();
            
            // 深拷贝新数据
            id = SafeStringDup(other.id);
             type = SafeStringDup(other.type);
            
            // 深拷贝animations列表
            node = other.animations.Head();
            while (node != nullptr && node != other.animations.End()) {
                char* animId = SafeStringDup(node->data_);
                if (animId) {
                    animations.PushBack(animId);
                }
                node = node->next_;
            }
        }
        return *this;
    }

    // 析构函数
    ~AnimationSet()
    {
        free(id);
        free(type);
        // 清理 animations 列表中的字符串
        ListNode<char*>* node = animations.Head();
        while (node != nullptr && node != animations.End()) {
            free(node->data_);
            node = node->next_;
        }
        animations.Clear();
    }

};

/**
 * @brief 动画预设配置
 */
struct AnimationPreset {
    char* name;                 // 预设名称
    AnimationProperty property; // 动画属性
    float from;                 // 起始值
    float to;                   // 结束值
    uint32_t duration;          // 持续时间
    char* easing;               // 缓动函数
    char* repeatMode;           // 重复模式
    int repeatCount;            // 重复次数

    AnimationPreset()
        : name(nullptr),
          property(AnimationProperty::OPACITY),
          from(0.0f),
          to(1.0f),
          duration(300),
          easing(nullptr),
          repeatMode(nullptr),
          repeatCount(1)
    {
    }
    
    // 拷贝构造函数
    AnimationPreset(const AnimationPreset& other)
        : property(other.property),
          from(other.from),
          to(other.to),
          duration(other.duration),
          repeatCount(other.repeatCount)
    {
        name = SafeStringDup(other.name);
         easing = SafeStringDup(other.easing);
         repeatMode = SafeStringDup(other.repeatMode);
    }
    
    // 赋值操作符
    AnimationPreset& operator=(const AnimationPreset& other) {
        if (this != &other) {
            // 释放原有内存
            free(name);
            free(easing);
            free(repeatMode);
            
            // 深拷贝新数据
            name = SafeStringDup(other.name);
             easing = SafeStringDup(other.easing);
             repeatMode = SafeStringDup(other.repeatMode);
            property = other.property;
            from = other.from;
            to = other.to;
            duration = other.duration;
            repeatCount = other.repeatCount;
        }
        return *this;
    }

    // 析构函数
    ~AnimationPreset()
    {
        free(name);
        free(easing);
        free(repeatMode);
    }

};

/**
 * @brief 完整的动画配置文档
 */
struct AnimationDocument {
    char* schema;                     // JSON Schema版本
    char* description;                // 描述信息
    List<AnimationSet> animationSets; // 动画集合列表
    List<AnimationConfig> animations; // 动画列表
    List<AnimationPreset> presets;    // 预设动画

    AnimationDocument() : schema(nullptr), description(nullptr) {}
    AnimationDocument(const AnimationDocument&) = delete;
    AnimationDocument& operator=(const AnimationDocument&) = delete;

    // 析构函数
    ~AnimationDocument()
    {
        free(schema);
        free(description);
        animations.Clear();
        animationSets.Clear();
        presets.Clear();
    }

};

/**
 * @brief 工具函数：字符串转换为动画属性枚举
 * @param propertyStr 属性字符串
 * @return 动画属性枚举值
 */
AnimationProperty StringToAnimationProperty(const char* propertyStr);

/**
 * @brief 工具函数：字符串转换为缓动类型枚举
 * @param easingStr 缓动字符串
 * @return 缓动类型枚举值
 */
EasingType StringToEasingType(const char* easingStr);

/**
 * @brief 工具函数：字符串转换为重复模式枚举
 * @param modeStr 模式字符串
 * @return 重复模式枚举值
 */
RepeatMode StringToRepeatMode(const char* modeStr);

} // namespace OHOS

#endif // UI_LITE_ANIMATION_CONFIG_H