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

#include "animator/animation_group.h"

namespace OHOS {

// AnimationGroup implementation
AnimationGroup::~AnimationGroup()
{
    // 清理动画列表，但不删除动画对象（由外部管理）
    animators_.Clear();
}

void AnimationGroup::AddAnimation(Animator* animator)
{
    if (animator == nullptr) {
        return;
    }

    // 检查是否已存在
    ListNode<Animator*>* node = animators_.Begin();
    while (node != nullptr && node != animators_.End()) {

        if (node->data_ == animator) {
            return; // 已存在，不重复添加
        }
        node = node->next_;
    }

    animators_.PushBack(animator);
    UpdateDuration();
}

void AnimationGroup::RemoveAnimation(Animator* animator)
{
    if (animator == nullptr) {
        return;
    }

    ListNode<Animator*>* node = animators_.Begin();
    while (node != nullptr && node != animators_.End()) {

        if (node->data_ == animator) {
            animators_.Remove(node);
            UpdateDuration();
            return;
        }
        node = node->next_;
    }
}

void AnimationGroup::ClearAnimations()
{
    animators_.Clear();
    SetTime(0);
}

uint32_t AnimationGroup::GetAnimationCount() const
{
    uint32_t count = 0;
    ListNode<Animator*>* node = animators_.Begin();
    while (node != nullptr && node != animators_.End()) {

        count++;
        node = node->next_;
    }
    return count;
}

void AnimationGroup::SetAnimationGroupCallback(AnimationGroupCallback* callback)
{
    callback_ = callback;
}

void AnimationGroup::Start()
{
    if (callback_ != nullptr) {
        callback_->OnGroupStart();
    }
    isStarted_ = true;
    Animator::Start();
}

void AnimationGroup::Stop()
{
    StopAllChildren();
    isStarted_ = false;
    if (callback_ != nullptr) {
        callback_->OnGroupEnd();
    }
    Animator::Stop();
}

void AnimationGroup::Pause()
{
    PauseAllChildren();
    Animator::Pause();
}

void AnimationGroup::Resume()
{
    ResumeAllChildren();
    Animator::Resume();
}

void AnimationGroup::StopAllChildren()
{
    ListNode<Animator*>* node = animators_.Begin();
    while (node != nullptr && node != animators_.End()) {

        if (node->data_ != nullptr) {
            node->data_->Stop();
        }
        node = node->next_;
    }
}

void AnimationGroup::PauseAllChildren()
{
    ListNode<Animator*>* node = animators_.Begin();
    while (node != nullptr && node != animators_.End()) {

        if (node->data_ != nullptr && node->data_->GetState() == Animator::START) {
            node->data_->Pause();
        }
        node = node->next_;
    }
}

void AnimationGroup::ResumeAllChildren()
{
    ListNode<Animator*>* node = animators_.Begin();
    while (node != nullptr && node != animators_.End()) {

        if (node->data_ != nullptr && node->data_->GetState() == Animator::PAUSE) {
            node->data_->Resume();
        }
        node = node->next_;
    }
}

void AnimationGroup::NotifyChildStart(Animator* animator)
{
    if (callback_ != nullptr) {
        callback_->OnChildStart(animator);
    }
}

void AnimationGroup::NotifyChildEnd(Animator* animator)
{
    if (callback_ != nullptr) {
        callback_->OnChildEnd(animator);
    }
}

// ParallelAnimationGroup implementation
void ParallelAnimationGroup::Callback(UIView* view)
{
    if (!isStarted_) {
        return;
    }

    bool allFinished = true;
    ListNode<Animator*>* node = animators_.Begin();
    while (node != nullptr && node != animators_.End()) {
        Animator* animator = node->data_;
        if (animator != nullptr) {
            if (animator->GetState() == Animator::STOP) {
                // 动画已结束，检查下一个
            } else if (animator->GetState() == Animator::START) {
                allFinished = false;
                // 动画正在运行，继续执行
            } else {
                allFinished = false;
            }
        }
        node = node->next_;
    }

    // 如果所有动画都结束了，停止组合动画
    if (allFinished) {
        Stop();
    }
}

void ParallelAnimationGroup::Start()
{
    AnimationGroup::Start();
    // 同时启动所有子动画
    ListNode<Animator*>* node = animators_.Begin();
    while (node != nullptr && node != animators_.End()) {

        if (node->data_ != nullptr) {
            NotifyChildStart(node->data_);
            node->data_->Start();
        }
        node = node->next_;
    }
}

void ParallelAnimationGroup::UpdateDuration()
{
    uint32_t maxDuration = 0;
    ListNode<Animator*>* node = animators_.Begin();
    while (node != nullptr && node != animators_.End()) {

        if (node->data_ != nullptr) {
            uint32_t duration = node->data_->GetTime();
            if (duration > maxDuration) {
                maxDuration = duration;
            }
        }
        node = node->next_;
    }
    SetTime(maxDuration);
}

// SequentialAnimationGroup implementation
void SequentialAnimationGroup::Callback(UIView* view)
{
    if (!isStarted_) {
        return;
    }

    Animator* currentAnimator = GetCurrentAnimator();
    if (currentAnimator == nullptr) {
        // 没有更多动画，结束组合动画
        Stop();
        return;
    }

    // 检查当前动画状态
    if (currentAnimator->GetState() == Animator::STOP) {
        // 当前动画结束，通知并启动下一个
        NotifyChildEnd(currentAnimator);
        currentIndex_++;

        Animator* nextAnimator = GetCurrentAnimator();
        if (nextAnimator != nullptr) {
            NotifyChildStart(nextAnimator);
            nextAnimator->Start();
        } else {
            // 所有动画都执行完毕
            Stop();
        }
    }
}

void SequentialAnimationGroup::Start()
{
    AnimationGroup::Start();
    currentIndex_ = 0;

    // 启动第一个动画
    Animator* firstAnimator = GetCurrentAnimator();
    if (firstAnimator != nullptr) {
        NotifyChildStart(firstAnimator);
        firstAnimator->Start();
    }
}

void SequentialAnimationGroup::Reset()
{
    currentIndex_ = 0;
    StopAllChildren();
}

void SequentialAnimationGroup::UpdateDuration()
{
    uint32_t totalDuration = 0;
    ListNode<Animator*>* node = animators_.Begin();
    while (node != nullptr && node != animators_.End()) {

        if (node->data_ != nullptr) {
            totalDuration += node->data_->GetTime();
        }
        node = node->next_;
    }
    SetTime(totalDuration);
}

Animator* SequentialAnimationGroup::GetCurrentAnimator()
{
    uint32_t index = 0;
    ListNode<Animator*>* node = animators_.Begin();
    while (node != nullptr && node != animators_.End()) {

        if (index == currentIndex_) {
            return node->data_;
        }
        index++;
        node = node->next_;
    }
    return nullptr;
}

} // namespace OHOS