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
#include "animator/property_animator.h"

#include "animator/animator_manager.h"
#include "animator/animator_event_callback.h"
#include "hal_tick.h"
#include <algorithm>
#include <iostream>
#include <vector>

namespace OHOS {
Animator::~Animator()
{
    // 触发销毁事件回调
    AnimatorState state = CreateAnimatorState();
    eventCallbacks_.TriggerEvent(ANIMATOR_EVENT_DESTROY, view_, state);
    
    AnimatorManager::GetInstance()->Remove(this);
    if (interpolator_) {
        delete interpolator_;
        interpolator_ = nullptr;
    }
}

void Animator::Start()
{
    if (GetState() == START) {
        return; // 已在运行或已暂停
    }

    // 处理开始延迟
    if (startDelay_ > 0) {
        SetState(STOP);
        // SetState(DELAY);
        // 这里应该设置一个定时器，但为简化省略 TODO
        return;
    } else {
        SetState(START);
        triggerStartEvent();
        resetRepeatCounter();
    }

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

    triggerStopEvent();

    AnimatorManager::GetInstance()->Remove(this);
}

void Animator::Pause()
{

    if (GetState() == START) {
        SetState(PAUSE);
    }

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

void Animator::Update()
{
    if (GetState() != START) {
        return;
    }

    uint32_t elapse = HALTick::GetInstance().GetElapseTime(lastRunTime_);
    lastRunTime_ = HALTick::GetInstance().GetTime();
    uint32_t oldRunTime = runTime_;
    runTime_ = (UINT32_MAX - elapse > runTime_) ? (runTime_ + elapse) : period_;

    // 计算当前进度并触发更新事件 TODO
    float progress = getProgress();
    triggerUpdateEvent(progress);

    if (!repeat_ && (runTime_ >= period_)) {
        runTime_ = period_;

        Stop();
        return;
    } else if (repeat_ && (runTime_ >= period_)) { // 处理重复逻辑
        if (repeatCount_ > 0) {
            repeatCounter_++;
            if (repeatCounter_ >= repeatCount_) {
                Stop();
                return;
            }
        }
        triggerRepeatEvent();
        runTime_ = 0;
    }
}

float Animator::getProgress() const
{
    if (period_ == 0) {
        return 1.0f;
    }

    // 计算原始进度 (0.0 到 1.0)
    float rawProgress = static_cast<float>(runTime_) / static_cast<float>(period_);
    rawProgress = (rawProgress > 1.0f) ? 1.0f : rawProgress;

    // 反向播放时反转进度
    // RepeatMode是REVERSE并且repeatCounter_是奇数,反转
    if (repeatMode_ == OHOS::RepeatMode::REVERSE && repeatCounter_ % 2 == 1) {
        rawProgress = 1.0f - rawProgress;
    }

    // 使用插值器计算缓动进度
    if (interpolator_) {
        return interpolator_->InterpolateNormalized(0.0f, 1.0f, rawProgress);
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

    return rawProgress;
}

void Animator::triggerStartEvent()
{
    if (callback_) {
        callback_->OnStart(*view_);
    }
}

void Animator::triggerUpdateEvent(float progress)
{
    if (callback_) {
        callback_->Callback(view_);
        callback_->OnUpdate(*view_, progress, NULL);
    }
}

void Animator::triggerStopEvent()
{
    if (callback_) {
        callback_->OnStop(*view_);
    }
}

void Animator::triggerRepeatEvent()
{
    if (callback_) {
        callback_->OnRepeat(*view_);
    }
}

} // namespace OHOS
