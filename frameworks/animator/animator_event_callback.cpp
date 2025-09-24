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

#include "animator/animator_event_callback.h"
#include "gfx_utils/mem_api.h"

namespace OHOS {

AnimatorEventCallbackManager::~AnimatorEventCallbackManager()
{
    ClearCallbacks();
}

bool AnimatorEventCallbackManager::AddCallback(AnimatorEventCallback* callback)
{
    if (callback == nullptr) {
        return false;
    }
    
    // 检查是否已存在
    for (uint32_t i = 0; i < callbackCount_; i++) {
        if (callbacks_[i] == callback) {
            return true; // 已存在，返回成功
        }
    }
    
    // 如果数组未初始化或空间不足，扩展数组
    if (callbacks_ == nullptr || callbackCount_ >= maxCallbacks_) {
        if (!ExpandCallbacks()) {
            return false;
        }
    }
    
    // 添加回调
    callbacks_[callbackCount_] = callback;
    callbackCount_++;
    
    return true;
}

bool AnimatorEventCallbackManager::RemoveCallback(AnimatorEventCallback* callback)
{
    if (callback == nullptr || callbacks_ == nullptr) {
        return false;
    }
    
    // 查找并移除回调
    for (uint32_t i = 0; i < callbackCount_; i++) {
        if (callbacks_[i] == callback) {
            // 将后面的元素前移
            for (uint32_t j = i; j < callbackCount_ - 1; j++) {
                callbacks_[j] = callbacks_[j + 1];
            }
            callbackCount_--;
            return true;
        }
    }
    
    return false;
}

void AnimatorEventCallbackManager::ClearCallbacks()
{
    if (callbacks_ != nullptr) {
        UIFree(callbacks_);
        callbacks_ = nullptr;
    }
    callbackCount_ = 0;
    maxCallbacks_ = 0;
}

void AnimatorEventCallbackManager::TriggerEvent(AnimatorEventType eventType, UIView* view, const AnimatorState& state)
{
    if (callbacks_ == nullptr || callbackCount_ == 0) {
        return;
    }
    
    // 遍历所有回调对象，触发相应事件
    for (uint32_t i = 0; i < callbackCount_; i++) {
        if (callbacks_[i] == nullptr) {
            continue;
        }
        
        try {
            // 调用通用事件回调
            callbacks_[i]->OnAnimatorEvent(eventType, view, state);
            
            // 调用具体事件回调
            switch (eventType) {
                case ANIMATOR_EVENT_START:
                    callbacks_[i]->OnAnimatorStart(view, state);
                    break;
                case ANIMATOR_EVENT_UPDATE:
                    callbacks_[i]->OnAnimatorUpdate(view, state);
                    break;
                case ANIMATOR_EVENT_END:
                    callbacks_[i]->OnAnimatorEnd(view, state);
                    break;
                case ANIMATOR_EVENT_PAUSE:
                    callbacks_[i]->OnAnimatorPause(view, state);
                    break;
                case ANIMATOR_EVENT_RESUME:
                    callbacks_[i]->OnAnimatorResume(view, state);
                    break;
                case ANIMATOR_EVENT_DESTROY:
                    callbacks_[i]->OnAnimatorDestroy(view, state);
                    break;
                case ANIMATOR_EVENT_REPEAT:
                    callbacks_[i]->OnAnimatorRepeat(view, state);
                    break;
                default:
                    break;
            }
        } catch (...) {
            // 捕获回调中的异常，防止影响其他回调和动画系统
            // 在实际项目中可以添加日志记录
        }
    }
}

bool AnimatorEventCallbackManager::ExpandCallbacks()
{
    uint32_t newMaxCallbacks = (maxCallbacks_ == 0) ? DEFAULT_MAX_CALLBACKS : maxCallbacks_ * 2;
    
    // 分配新的内存
    AnimatorEventCallback** newCallbacks = static_cast<AnimatorEventCallback**>(
        UIMalloc(sizeof(AnimatorEventCallback*) * newMaxCallbacks));
    
    if (newCallbacks == nullptr) {
        return false;
    }
    
    // 复制现有回调
    if (callbacks_ != nullptr && callbackCount_ > 0) {
        for (uint32_t i = 0; i < callbackCount_; i++) {
            newCallbacks[i] = callbacks_[i];
        }
        UIFree(callbacks_);
    }
    
    // 初始化新分配的空间
    for (uint32_t i = callbackCount_; i < newMaxCallbacks; i++) {
        newCallbacks[i] = nullptr;
    }
    
    callbacks_ = newCallbacks;
    maxCallbacks_ = newMaxCallbacks;
    
    return true;
}

} // namespace OHOS