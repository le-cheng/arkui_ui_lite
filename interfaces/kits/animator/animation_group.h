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
 * @brief 定义UI动画组合系统。
 *
 * @since 1.0
 * @version 1.0
 */

/**
 * @file animation_group.h
 *
 * @brief 定义动画组合的接口和实现。
 *
 * @since 1.0
 * @version 1.0
 */

#ifndef GRAPHIC_LITE_ANIMATION_GROUP_H
#define GRAPHIC_LITE_ANIMATION_GROUP_H

#include "animator/animator.h"
#include "gfx_utils/list.h"

namespace OHOS {

/**
 * @brief 动画组合回调接口
 *
 * 提供动画组合的生命周期回调
 *
 * @since 1.0
 * @version 1.0
 */
class AnimationGroupCallback {
public:
    /**
     * @brief 动画组合开始回调
     */
    virtual void OnGroupStart() {}
    
    /**
     * @brief 动画组合结束回调
     */
    virtual void OnGroupEnd() {}
    
    /**
     * @brief 子动画开始回调
     *
     * @param animator 开始的子动画
     */
    virtual void OnChildStart(Animator* animator) {}
    
    /**
     * @brief 子动画结束回调
     *
     * @param animator 结束的子动画
     */
    virtual void OnChildEnd(Animator* animator) {}
    
    virtual ~AnimationGroupCallback() {}
};

/**
 * @brief 动画组合基类
 *
 * 提供动画组合的基本功能
 *
 * @since 1.0
 * @version 1.0
 */
class AnimationGroup : public Animator, public AnimatorCallback {
public:
    /**
     * @brief 构造函数
     */
    AnimationGroup() : Animator(this, nullptr, 0, false), callback_(nullptr), isStarted_(false) {}
    
    /**
     * @brief 析构函数
     */
    virtual ~AnimationGroup();
    
    /**
     * @brief 添加子动画
     *
     * @param animator 要添加的动画
     */
    virtual void AddAnimation(Animator* animator);
    
    /**
     * @brief 移除子动画
     *
     * @param animator 要移除的动画
     */
    virtual void RemoveAnimation(Animator* animator);
    
    /**
     * @brief 清空所有子动画
     */
    virtual void ClearAnimations();
    
    /**
     * @brief 获取子动画数量
     *
     * @return 子动画数量
     */
    uint32_t GetAnimationCount() const;
    
    /**
     * @brief 设置动画组合回调
     *
     * @param callback 回调对象
     */
    void SetAnimationGroupCallback(AnimationGroupCallback* callback);
    
    /**
     * @brief 开始动画组合
     */
    void Start();
    
    /**
     * @brief 停止动画组合
     */
    void Stop();
    
    /**
     * @brief 暂停动画组合
     */
    void Pause();
    
    /**
     * @brief 恢复动画组合
     */
    void Resume();
    
    // 纯虚函数，由子类实现具体的动画组合逻辑
    virtual void Callback(UIView* view) override = 0;
    
protected:
    /**
     * @brief 更新动画组合的总时长
     */
    virtual void UpdateDuration() = 0;
    
    /**
     * @brief 停止所有子动画
     */
    void StopAllChildren();
    
    /**
     * @brief 暂停所有子动画
     */
    void PauseAllChildren();
    
    /**
     * @brief 恢复所有子动画
     */
    void ResumeAllChildren();
    
    /**
     * @brief 通知子动画开始
     *
     * @param animator 开始的子动画
     */
    void NotifyChildStart(Animator* animator);
    
    /**
     * @brief 通知子动画结束
     *
     * @param animator 结束的子动画
     */
    void NotifyChildEnd(Animator* animator);
    
protected:
    List<Animator*> animators_;                 // 子动画列表
    AnimationGroupCallback* callback_;          // 动画组合回调
    bool isStarted_;                            // 是否已开始
};

/**
 * @brief 并行动画组合
 *
 * 所有子动画同时执行
 *
 * @since 1.0
 * @version 1.0
 */
class ParallelAnimationGroup : public AnimationGroup {
public:
    /**
     * @brief 构造函数
     */
    ParallelAnimationGroup() : AnimationGroup() {}
    
    /**
     * @brief 析构函数
     */
    virtual ~ParallelAnimationGroup() {}
    
    /**
     * @brief 并行动画回调实现
     */
    void Callback(UIView* view) override;
    
    /**
     * @brief 开始并行动画
     */
    void Start();
    
protected:
    /**
     * @brief 更新并行动画的总时长（取最长的子动画时长）
     */
    void UpdateDuration() override;
};

/**
 * @brief 顺序动画组合
 *
 * 子动画按添加顺序依次执行
 *
 * @since 1.0
 * @version 1.0
 */
class SequentialAnimationGroup : public AnimationGroup {
public:
    /**
     * @brief 构造函数
     */
    SequentialAnimationGroup() : AnimationGroup(), currentIndex_(0) {}
    
    /**
     * @brief 析构函数
     */
    virtual ~SequentialAnimationGroup() {}
    
    /**
     * @brief 顺序动画回调实现
     */
    void Callback(UIView* view) override;
    
    /**
     * @brief 开始顺序动画
     */
    void Start();
    
    /**
     * @brief 重置顺序动画
     */
    void Reset();
    
protected:
    /**
     * @brief 更新顺序动画的总时长（所有子动画时长之和）
     */
    void UpdateDuration() override;
    
    /**
     * @brief 获取当前应该执行的动画
     *
     * @return 当前动画指针，如果没有则返回nullptr
     */
    Animator* GetCurrentAnimator();
    
private:
    uint32_t currentIndex_;     // 当前执行的动画索引
};

} // namespace OHOS

#endif // GRAPHIC_LITE_ANIMATION_GROUP_H
/** @} */