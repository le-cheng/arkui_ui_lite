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
#include "animator/animator_manager.h"

namespace OHOS {

// IntEvaluator实现
int16_t IntEvaluator::Evaluate(int16_t startValue, int16_t endValue, float fraction)
{
    return static_cast<int16_t>(startValue + (endValue - startValue) * fraction);
}

// FloatEvaluator实现
float FloatEvaluator::Evaluate(float startValue, float endValue, float fraction)
{
    return startValue + (endValue - startValue) * fraction;
}

// PropertyAnimatorCallback实现
void PropertyAnimatorCallback::OnAnimatorStart(UIView* view, const AnimatorState& state)
{
    OnStart(view); // 调用兼容接口
}

void PropertyAnimatorCallback::OnAnimatorUpdate(UIView* view, const AnimatorState& state)
{
    OnUpdate(view, state.progress); // 调用兼容接口
}

void PropertyAnimatorCallback::OnAnimatorEnd(UIView* view, const AnimatorState& state)
{
    OnEnd(view); // 调用兼容接口
}

// PropertyAnimator模板类实现
template<typename T>
PropertyAnimator<T>::~PropertyAnimator()
{
    // 注意：不删除setter_和evaluator_，由外部管理
}

template<typename T>
void PropertyAnimator<T>::SetEasingFunction(EasingFunc easingFunc)
{
    easingFunc_ = easingFunc;
}

template<typename T>
void PropertyAnimator<T>::SetPropertyAnimatorCallback(PropertyAnimatorCallback* callback)
{
    callback_ = callback;
}

template<typename T>
void PropertyAnimator<T>::SetStartValue(T startValue)
{
    startValue_ = startValue;
}

template<typename T>
void PropertyAnimator<T>::SetEndValue(T endValue)
{
    endValue_ = endValue;
}

template<typename T>
T PropertyAnimator<T>::GetStartValue() const
{
    return startValue_;
}

template<typename T>
T PropertyAnimator<T>::GetEndValue() const
{
    return endValue_;
}

template<typename T>
void PropertyAnimator<T>::Callback(UIView* view)
{
    if (target_ == nullptr || setter_ == nullptr || evaluator_ == nullptr) {
        return;
    }
    
    // 计算动画进度
    float fraction = 0.0f;
    if (GetTime() > 0) {
        fraction = static_cast<float>(GetRunTime()) / static_cast<float>(GetTime());
        if (fraction > 1.0f) {
            fraction = 1.0f;
        }
    }
    
    // 应用缓动函数
    if (easingFunc_ != nullptr) {
        int16_t easedValue = easingFunc_(0, 1000, GetRunTime(), GetTime());
        fraction = static_cast<float>(easedValue) / 1000.0f;
    }
    
    // 计算当前属性值
    T currentValue = evaluator_->Evaluate(startValue_, endValue_, fraction);
    
    // 设置属性值
    setter_->SetProperty(target_, currentValue);
    
    // 调用用户回调
    if (callback_ != nullptr) {
        callback_->OnUpdate(view, fraction);
    }
}

template<typename T>
void PropertyAnimator<T>::OnStop(UIView& view)
{
    // 确保动画结束时设置为最终值
    if (target_ != nullptr && setter_ != nullptr) {
        setter_->SetProperty(target_, endValue_);
    }
    
    if (callback_ != nullptr) {
        callback_->OnEnd(&view);
    }
}

template<typename T>
void PropertyAnimator<T>::Start()
{
    // 注册属性动画回调到事件回调系统
    if (callback_ != nullptr) {
        AddEventCallback(callback_);
    }
    
    Animator::Start();
}

template<typename T>
void PropertyAnimator<T>::Stop()
{
    // 移除属性动画回调
    if (callback_ != nullptr) {
        RemoveEventCallback(callback_);
    }
    
    Animator::Stop();
}

// 显式实例化常用类型
template class PropertyAnimator<int16_t>;
template class PropertyAnimator<float>;
template class PropertyAnimator<uint16_t>;
template class PropertyAnimator<int32_t>;

} // namespace OHOS