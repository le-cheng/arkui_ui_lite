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
 * @addtogroup UI_Animator
 * @{
 *
 * @brief 定义UI属性动画效果和匹配的缓动曲线。
 *
 * @since 1.0
 * @version 1.0
 */

/**
 * @file property_animator.h
 *
 * @brief 定义属性动画器的接口和实现。
 *
 * @since 1.0
 * @version 1.0
 */

#ifndef GRAPHIC_LITE_PROPERTY_ANIMATOR_H
#define GRAPHIC_LITE_PROPERTY_ANIMATOR_H

#include "animator/animator.h"
#include "animator/easing_equation.h"
#include "animator/animator_event_callback.h"
#include "components/ui_view.h"

namespace OHOS {

/**
 * @brief 属性估值器接口
 *
 * 定义如何根据动画进度计算属性值的接口
 *
 * @since 1.0
 * @version 1.0
 */
template<typename T>
class PropertyEvaluator {
public:
    /**
     * @brief 根据动画进度计算属性值
     *
     * @param startValue 起始值
     * @param endValue 结束值
     * @param fraction 动画进度 (0.0 - 1.0)
     * @return 计算出的属性值
     */
    virtual T Evaluate(T startValue, T endValue, float fraction) = 0;
    
    virtual ~PropertyEvaluator() {}
};

/**
 * @brief 整型属性估值器
 */
class IntEvaluator : public PropertyEvaluator<int16_t> {
public:
    int16_t Evaluate(int16_t startValue, int16_t endValue, float fraction) override;
};

/**
 * @brief 浮点型属性估值器
 */
class FloatEvaluator : public PropertyEvaluator<float> {
public:
    float Evaluate(float startValue, float endValue, float fraction) override;
};

/**
 * @brief 属性设置器接口
 *
 * 定义如何将计算出的属性值应用到目标对象的接口
 *
 * @since 1.0
 * @version 1.0
 */
template<typename T>
class PropertySetter {
public:
    /**
     * @brief 设置属性值到目标对象
     *
     * @param target 目标对象
     * @param value 属性值
     */
    virtual void SetProperty(void* target, T value) = 0;
    
    virtual ~PropertySetter() {}
};

/**
 * @brief 属性动画器回调接口
 *
 * 扩展AnimatorEventCallback，提供属性动画的回调机制
 *
 * @since 1.0
 * @version 1.0
 */
class PropertyAnimatorCallback : public AnimatorEventCallback {
public:
    /**
     * @brief 动画更新回调（兼容旧接口）
     *
     * @param view 目标视图
     * @param fraction 动画进度 (0.0 - 1.0)
     */
    virtual void OnUpdate(UIView* view, float fraction) {}
    
    /**
     * @brief 动画开始回调（兼容旧接口）
     *
     * @param view 目标视图
     */
    virtual void OnStart(UIView* view) {}
    
    /**
     * @brief 动画结束回调（兼容旧接口）
     *
     * @param view 目标视图
     */
    virtual void OnEnd(UIView* view) {}
    
    // 重写AnimatorEventCallback的方法，提供默认实现
    void OnAnimatorStart(UIView* view, const AnimatorState& state) override;
    void OnAnimatorUpdate(UIView* view, const AnimatorState& state) override;
    void OnAnimatorEnd(UIView* view, const AnimatorState& state) override;
    
    virtual ~PropertyAnimatorCallback() {}
};

/**
 * @brief 属性动画器
 *
 * 基于现有Animator类，提供对任意数值属性的动画支持
 *
 * @since 1.0
 * @version 1.0
 */
template<typename T>
class PropertyAnimator : public Animator, public AnimatorCallback {
public:
    /**
     * @brief 构造函数
     *
     * @param target 目标对象
     * @param setter 属性设置器
     * @param evaluator 属性估值器
     * @param startValue 起始值
     * @param endValue 结束值
     * @param duration 动画时长(毫秒)
     * @param repeat 是否重复
     */
    PropertyAnimator(void* target, PropertySetter<T>* setter, PropertyEvaluator<T>* evaluator,
                    T startValue, T endValue, uint32_t duration, bool repeat = false)
        : Animator(this, nullptr, duration, repeat),
          target_(target),
          setter_(setter),
          evaluator_(evaluator),
          startValue_(startValue),
          endValue_(endValue),
          easingFunc_(EasingEquation::LinearEaseNone),
          callback_(nullptr)
    {
    }
    
    /**
     * @brief 析构函数
     */
    virtual ~PropertyAnimator();
    
    /**
     * @brief 设置缓动函数
     *
     * @param easingFunc 缓动函数
     */
    void SetEasingFunction(EasingFunc easingFunc);
    
    /**
     * @brief 设置属性动画回调
     *
     * @param callback 回调对象
     */
    void SetPropertyAnimatorCallback(PropertyAnimatorCallback* callback);
    
    /**
     * @brief 设置起始值
     *
     * @param startValue 起始值
     */
    void SetStartValue(T startValue);
    
    /**
     * @brief 设置结束值
     *
     * @param endValue 结束值
     */
    void SetEndValue(T endValue);
    
    /**
     * @brief 获取起始值
     *
     * @return 起始值
     */
    T GetStartValue() const;
    
    /**
     * @brief 获取结束值
     *
     * @return 结束值
     */
    T GetEndValue() const;
    
    // 重写AnimatorCallback接口
    void Callback(UIView* view) override;
    
    void OnStop(UIView& view) override;
    
    /**
     * @brief 重写Start方法，添加开始回调
     */
    void Start();
    
    /**
     * @brief 重写Stop方法，清理回调
     */
    void Stop();
    
private:
    void* target_;                          // 目标对象
    PropertySetter<T>* setter_;             // 属性设置器
    PropertyEvaluator<T>* evaluator_;       // 属性估值器
    T startValue_;                          // 起始值
    T endValue_;                            // 结束值
    EasingFunc easingFunc_;                 // 缓动函数
    PropertyAnimatorCallback* callback_;    // 属性动画回调
};

} // namespace OHOS

#endif // GRAPHIC_LITE_PROPERTY_ANIMATOR_H
/** @} */