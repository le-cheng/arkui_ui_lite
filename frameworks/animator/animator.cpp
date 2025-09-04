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

#include "animator/animator.h"

#include "animator/animator_manager.h"
#include "animator/animator_event_callback.h"
#include "hal_tick.h"

namespace OHOS {
Animator::~Animator()
{
    // 触发销毁事件回调
    AnimatorState state = CreateAnimatorState();
    eventCallbacks_.TriggerEvent(ANIMATOR_EVENT_DESTROY, view_, state);
    
    AnimatorManager::GetInstance()->Remove(this);
}

void Animator::Start()
{
    SetState(START);
    runTime_ = 0;
    lastRunTime_ = HALTick::GetInstance().GetTime();
    
    // 触发开始事件回调
    AnimatorState state = CreateAnimatorState();
    eventCallbacks_.TriggerEvent(ANIMATOR_EVENT_START, view_, state);
    
    AnimatorManager::GetInstance()->Add(this);
}

void Animator::Stop()
{
    SetState(STOP);
    
    // 触发结束事件回调
    AnimatorState state = CreateAnimatorState();
    eventCallbacks_.TriggerEvent(ANIMATOR_EVENT_END, view_, state);
    
    if (callback_ != nullptr) {
        callback_->OnStop(*view_);
    }
    AnimatorManager::GetInstance()->Remove(this);
}

void Animator::Pause()
{
    SetState(PAUSE);
    
    // 触发暂停事件回调
    AnimatorState state = CreateAnimatorState();
    eventCallbacks_.TriggerEvent(ANIMATOR_EVENT_PAUSE, view_, state);
    
    AnimatorManager::GetInstance()->Remove(this);
}

void Animator::Resume()
{
    SetState(START);
    lastRunTime_ = HALTick::GetInstance().GetTime();
    
    // 触发恢复事件回调
    AnimatorState state = CreateAnimatorState();
    eventCallbacks_.TriggerEvent(ANIMATOR_EVENT_RESUME, view_, state);
    
    AnimatorManager::GetInstance()->Add(this);
}

void Animator::Run()
{
    uint32_t elapse = HALTick::GetInstance().GetElapseTime(lastRunTime_);
    lastRunTime_ = HALTick::GetInstance().GetTime();
    uint32_t oldRunTime = runTime_;
    runTime_ = (UINT32_MAX - elapse > runTime_) ? (runTime_ + elapse) : period_;

    // 检查是否完成一轮动画
    bool cycleCompleted = (oldRunTime < period_) && (runTime_ >= period_);
    
    if (!repeat_ && (runTime_ >= period_)) {
        runTime_ = period_;
        
        // 触发最后一次更新事件回调
        AnimatorState state = CreateAnimatorState();
        eventCallbacks_.TriggerEvent(ANIMATOR_EVENT_UPDATE, view_, state);
        
        if (callback_ != nullptr) {
            callback_->Callback(view_);
        }
        Stop();
        return;
    }
    
    // 处理重复动画
    if (repeat_ && cycleCompleted) {
        repeatCount_++;
        runTime_ = runTime_ - period_; // 重置运行时间，保留超出部分
        
        // 触发重复事件回调
        AnimatorState state = CreateAnimatorState();
        eventCallbacks_.TriggerEvent(ANIMATOR_EVENT_REPEAT, view_, state);
    }
    
    // 触发更新事件回调
    AnimatorState state = CreateAnimatorState();
    eventCallbacks_.TriggerEvent(ANIMATOR_EVENT_UPDATE, view_, state);

    if (callback_ != nullptr) {
        callback_->Callback(view_);
    }
}
} // namespace OHOS
