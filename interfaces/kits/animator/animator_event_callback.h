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
 * @brief 定义动画事件回调系统。
 *
 * @since 1.0
 * @version 1.0
 */

/**
 * @file animator_event_callback.h
 *
 * @brief 定义动画事件回调接口和相关结构。
 *
 * @since 1.0
 * @version 1.0
 */

#ifndef GRAPHIC_LITE_ANIMATOR_EVENT_CALLBACK_H
#define GRAPHIC_LITE_ANIMATOR_EVENT_CALLBACK_H

#include "components/ui_view.h"

namespace OHOS {

/**
 * @brief 动画状态信息结构
 *
 * 包含动画当前状态的详细信息
 *
 * @since 1.0
 * @version 1.0
 */
struct AnimatorState {
    uint8_t state;          // 动画状态 (STOP, START, PAUSE, RUNNING)
    uint32_t currentTime;   // 当前运行时间 (毫秒)
    uint32_t totalTime;     // 总时长 (毫秒)
    float progress;         // 动画进度 (0.0 - 1.0)
    bool isRepeating;       // 是否重复播放
    uint32_t repeatCount;   // 当前重复次数
    
    /**
     * @brief 构造函数
     */
    AnimatorState() : state(0), currentTime(0), totalTime(0), progress(0.0f), 
                     isRepeating(false), repeatCount(0) {}
    
    /**
     * @brief 带参数构造函数
     */
    AnimatorState(uint8_t s, uint32_t current, uint32_t total, float prog, 
                 bool repeat, uint32_t count = 0)
        : state(s), currentTime(current), totalTime(total), progress(prog),
          isRepeating(repeat), repeatCount(count) {}
};

/**
 * @brief 动画事件类型枚举
 *
 * 定义所有支持的动画事件类型
 *
 * @since 1.0
 * @version 1.0
 */
enum AnimatorEventType {
    ANIMATOR_EVENT_START = 0,    // 动画开始事件
    ANIMATOR_EVENT_UPDATE,       // 动画更新事件
    ANIMATOR_EVENT_END,          // 动画结束事件
    ANIMATOR_EVENT_PAUSE,        // 动画暂停事件
    ANIMATOR_EVENT_RESUME,       // 动画恢复事件
    ANIMATOR_EVENT_DESTROY,      // 动画销毁事件
    ANIMATOR_EVENT_REPEAT        // 动画重复事件
};

/**
 * @brief 增强的动画事件回调接口
 *
 * 提供完整的动画生命周期事件回调机制
 *
 * @since 1.0
 * @version 1.0
 */
class AnimatorEventCallback {
public:
    /**
     * @brief 动画开始回调
     *
     * 在动画开始播放时触发
     *
     * @param view 目标视图
     * @param state 动画状态信息
     */
    virtual void OnAnimatorStart(UIView* view, const AnimatorState& state) {}
    
    /**
     * @brief 动画更新回调
     *
     * 在动画每一帧更新时触发
     *
     * @param view 目标视图
     * @param state 动画状态信息
     */
    virtual void OnAnimatorUpdate(UIView* view, const AnimatorState& state) {}
    
    /**
     * @brief 动画结束回调
     *
     * 在动画正常结束时触发
     *
     * @param view 目标视图
     * @param state 动画状态信息
     */
    virtual void OnAnimatorEnd(UIView* view, const AnimatorState& state) {}
    
    /**
     * @brief 动画暂停回调
     *
     * 在动画被暂停时触发
     *
     * @param view 目标视图
     * @param state 动画状态信息
     */
    virtual void OnAnimatorPause(UIView* view, const AnimatorState& state) {}
    
    /**
     * @brief 动画恢复回调
     *
     * 在动画从暂停状态恢复时触发
     *
     * @param view 目标视图
     * @param state 动画状态信息
     */
    virtual void OnAnimatorResume(UIView* view, const AnimatorState& state) {}
    
    /**
     * @brief 动画销毁回调
     *
     * 在动画被销毁时触发
     *
     * @param view 目标视图
     * @param state 动画状态信息
     */
    virtual void OnAnimatorDestroy(UIView* view, const AnimatorState& state) {}
    
    /**
     * @brief 动画重复回调
     *
     * 在动画开始新一轮重复时触发
     *
     * @param view 目标视图
     * @param state 动画状态信息
     */
    virtual void OnAnimatorRepeat(UIView* view, const AnimatorState& state) {}
    
    /**
     * @brief 通用事件回调
     *
     * 可以处理所有类型的动画事件
     *
     * @param eventType 事件类型
     * @param view 目标视图
     * @param state 动画状态信息
     */
    virtual void OnAnimatorEvent(AnimatorEventType eventType, UIView* view, const AnimatorState& state) {}
    
    /**
     * @brief 析构函数
     */
    virtual ~AnimatorEventCallback() {}
};

/**
 * @brief 动画事件回调管理器
 *
 * 管理多个回调对象，支持回调链
 *
 * @since 1.0
 * @version 1.0
 */
class AnimatorEventCallbackManager {
public:
    /**
     * @brief 构造函数
     */
    AnimatorEventCallbackManager() : callbacks_(nullptr), callbackCount_(0), maxCallbacks_(0) {}
    
    /**
     * @brief 析构函数
     */
    ~AnimatorEventCallbackManager();
    
    /**
     * @brief 添加回调对象
     *
     * @param callback 回调对象指针
     * @return 是否添加成功
     */
    bool AddCallback(AnimatorEventCallback* callback);
    
    /**
     * @brief 移除回调对象
     *
     * @param callback 回调对象指针
     * @return 是否移除成功
     */
    bool RemoveCallback(AnimatorEventCallback* callback);
    
    /**
     * @brief 清空所有回调
     */
    void ClearCallbacks();
    
    /**
     * @brief 触发事件回调
     *
     * @param eventType 事件类型
     * @param view 目标视图
     * @param state 动画状态信息
     */
    void TriggerEvent(AnimatorEventType eventType, UIView* view, const AnimatorState& state);
    
    /**
     * @brief 获取回调数量
     *
     * @return 回调数量
     */
    uint32_t GetCallbackCount() const { return callbackCount_; }
    
private:
    static const uint32_t DEFAULT_MAX_CALLBACKS = 8;  // 默认最大回调数量
    
    AnimatorEventCallback** callbacks_;  // 回调对象数组
    uint32_t callbackCount_;            // 当前回调数量
    uint32_t maxCallbacks_;             // 最大回调数量
    
    /**
     * @brief 扩展回调数组容量
     *
     * @return 是否扩展成功
     */
    bool ExpandCallbacks();
};

} // namespace OHOS

#endif // GRAPHIC_LITE_ANIMATOR_EVENT_CALLBACK_H
/** @} */