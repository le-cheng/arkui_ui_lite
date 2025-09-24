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
 * @brief Defines UI animation effects and provides matched curves.
 *
 * @since 1.0
 * @version 1.0
 */

/**
 * @file animator.h
 *
 * @brief Defines the attributes and common functions of the animator module.
 *
 * @since 1.0
 * @version 1.0
 */

#ifndef GRAPHIC_LITE_ANIMATOR_H
#define GRAPHIC_LITE_ANIMATOR_H

#include "animator/easing_equation.h"
#include "animator/animator_event_callback.h"
#include "components/ui_view.h"
#include "Interpolator.h"
#include "animation_config.h"

namespace OHOS {
/**
 * @brief Represents the animator callback.
 *
 * You need to implement the callback function to produce specific animator effects.
 *
 * @since 1.0
 * @version 1.0
 */
class AnimatorCallback : public HeapBase {
public:
    /**
     * @brief Called when each frame starts. This is a pure virtual function, which needs your inheritance
     *        and implementation.
     *
     * @param view Indicates the <b>UIView</b> instance, which is added from the constructor of
     *             the <b>Animator</b> class.
     * @since 1.0
     * @version 1.0
     */
    virtual void Callback(UIView* view) = 0;

    /**
     * @brief A default destructor used to delete an <b>AnimatorCallback</b> instance.
     *
     * @since 1.0
     * @version 1.0
     */
    virtual ~AnimatorCallback() {}
    virtual void OnStart(UIView& view) {}
    virtual void OnStop(UIView& view) {}
    virtual void OnUpdate(UIView& view, float progress, const void* value) {}
    virtual void OnRepeat(UIView& view) {}

};

/**
 * @brief Represents an animator.
 *
 * This class is used to set the animator attributes, such as the duration, whether an animator is repeated,
 * start and stop of an animator.
 *
 * @see Animator
 * @since 1.0
 * @version 1.0
 */
class Animator : public HeapBase {
public:
    /**
     * @brief Enumerates the states of this animator.
     */
    enum : uint8_t {
        /** Stop */
        STOP,
        /** Start */
        START,
        /** Pause */
        PAUSE,
        /** Running (reserved and not used currently) */
        RUNNING
    };



    /**
     * @brief A default constructor used to create an <b>Animator</b> instance.
     *
     * @since 1.0
     * @version 1.0
     */
    Animator()
        : callback_(nullptr), view_(nullptr), state_(STOP), period_(0), repeat_(false),
        runTime_(0), lastRunTime_(0), interpolator_(new Interpolator()) {}

    /**
     * @brief A constructor used to create an <b>Animator</b> instance.
     *
     * @param callback Indicates the animator callback for producing animator effects.
     *                 For details, see {@link AnimatorCallback}.
     * @param view     Indicates the <b>UIView</b> instance bound to an animator, which can be used when invoking
     *                 the animator callback.
     * @param time     Indicates the duration of this animator, in milliseconds.
     * @param repeat   Specifies whether to repeat this animator. <b>true</b> indicates the animator is repeated,
     *                 and <b>false</b> (default value) indicates the animator is played once.
     * @since 1.0
     * @version 1.0
     */
    Animator(AnimatorCallback* callback, UIView* view, uint32_t time, bool repeat)
        : callback_(callback), view_(view), state_(STOP), period_(time), repeat_(repeat),
        runTime_(0), lastRunTime_(0), interpolator_(new Interpolator()) {}


    /**
     * @brief A destructor used to delete the <b>Animator</b> instance.
     *
     * @since 1.0
     * @version 1.0
     */
    virtual ~Animator();

    /**
     * @brief Starts this animator.
     *
     * @see Stop
     * @since 1.0
     * @version 1.0
     */
    virtual void Start();

    /**
     * @brief Stops this animator.
     *
     * @see Start
     * @since 1.0
     * @version 1.0
     */
    void Stop();

    /**
     * @brief Pauses this animator.
     *
     * @see Resume
     * @since 1.0
     * @version 1.0
     */
    virtual void Pause();

    /**
     * @brief Resumes this animator from where it was paused.
     *
     * @see Pause
     * @since 1.0
     * @version 1.0
     */
    virtual void Resume();

    /**
     * @brief 设置动画开始前的延迟
     * @param delay 延迟时间
     */
    virtual void setDelay(uint32_t delay)
    {
        startDelay_ = delay;
    }

    /**
     * @brief 设置重复次数
     * @param count 重复次数（0表示不重复，-1表示无限重复）
     */
    virtual void setRepeatCount(int count)
    {
        repeatCount_ = count;
        repeatCounter_ = 0;
    }

    /**
     * @brief 设置重复模式
     * @param mode 重复模式
     */
    virtual void setRepeatMode(OHOS::RepeatMode mode)
    {
        repeatMode_ = mode;
    }

    /**
     * @brief 检查动画是否正在运行
     * @return true如果正在运行，否则false
     */
    virtual bool isRunning() const
    {
        return state_ == START;
    }

    /**
     * @brief 检查动画是否已暂停
     * @return true如果已暂停，否则false
     */
    virtual bool isPaused() const
    {
        return state_ == PAUSE;
    }

    /**
     * @brief 获取动画进度
     * @return 进度值（0.0-1.0）
     */
    virtual float getProgress() const;



    /**
     * @brief Obtains the current state of this animator.
     *
     * @return Returns the current animator state, which can be {@link START}, {@link STOP}, or {@link PAUSE}.
     * @see SetState
     * @since 1.0
     * @version 1.0
     */
    uint8_t GetState() const
    {
        return state_;
    }

    /**
     * @brief Sets the current state for this animator.
     *
     * @param state Indicates the current animator state to set, which can be {@link STOP}, {@link START},
     *              or {@link PAUSE}.
     * @see GetState
     * @since 1.0
     * @version 1.0
     */
    void SetState(uint8_t state)
    {
        state_ = state;
    }

    /**
     * @brief Obtains the total duration of this animator.
     *
     * @return Returns the total duration.
     * @see SetTime
     * @since 1.0
     * @version 1.0
     */
    uint32_t GetTime() const
    {
        return period_;
    }

    /**
     * @brief Sets the total duration for this animator.
     *
     * @param time Indicates the total duration to set, in milliseconds.
     * @see GetTime
     * @since 1.0
     * @version 1.0
     */
    void SetTime(uint32_t period)
    {
        period_ = period;
    }

    /**
     * @brief Obtains the running time of this animator.
     *
     * @return Returns the running time.
     * @see SetRunTime
     * @since 1.0
     * @version 1.0
     */
    uint32_t GetRunTime() const
    {
        return runTime_;
    }

    /**
     * @brief Sets the running time for this animator.
     *
     * @param runTime Indicates the running time to set, in milliseconds.
     * @see GetRunTime
     * @since 1.0
     * @version 1.0
     */
    void SetRunTime(uint32_t runTime)
    {
        runTime_ = runTime;
    }

    /**
     * @brief Checks whether this animator is repeated.
     *
     * @return Returns <b>true</b> if the animator is repeated; returns <b>false</b> if the animator is played once.
     * @since 1.0
     * @version 1.0
     */
    bool IsRepeat() const
    {
        return repeat_;
    }


    void Update();

    /**
     * @brief Sets the interpolator for this animator.
     *
     * @param interpolator Pointer to the interpolator to use. The animator takes ownership.
     * @since 1.0
     * @version 1.0
     */
    void SetInterpolator(Interpolator* interpolator)
    {
        if (interpolator_) {
            delete interpolator_;
        }
        interpolator_ = interpolator;
    }

    /**
     * @brief Sets the interpolator for this animator using easing type.
     *
     * @param easingType The easing type to use for interpolation.
     * @since 1.0
     * @version 1.0
     */
    void SetInterpolator(EasingType easingType)
    {
        if (interpolator_) {
            delete interpolator_;
        }
        interpolator_ = new Interpolator(easingType);
    }

    /**
     * @brief Sets the interpolator using custom Bezier curve parameters.
     *
     * @param bezierParams The Bezier curve parameters to use for interpolation.
     * @since 1.0
     * @version 1.0
     */
    void SetInterpolator(const BezierParams& bezierParams)
    {
        if (interpolator_) {
            delete interpolator_;
        }
        interpolator_ = new Interpolator(bezierParams);
    }

    /**
     * @brief Sets the back easing overshoot parameter for the current interpolator.
     *
     * @param overshoot The overshoot value for back easing (default is 1.70158).
     * @since 1.0
     * @version 1.0
     */
    void SetBackOvershoot(float overshoot)
    {
        if (interpolator_) {
            interpolator_->SetBackOvershoot(overshoot);
        }
    }

    void SetBackEaseInterpolator(EasingType easingType, float overshoot = 1.70158f)
    {
        SetInterpolator(easingType);
        SetBackOvershoot(overshoot);
    }

    /**
     * @brief Creates a custom Bezier curve interpolator with specified control points.
     *
     * @param x1 First control point X coordinate (0.0 to 1.0).
     * @param y1 First control point Y coordinate.
     * @param x2 Second control point X coordinate (0.0 to 1.0).
     * @param y2 Second control point Y coordinate.
     * @since 1.0
     * @version 1.0
     */
    void SetCustomBezierInterpolator(float x1, float y1, float x2, float y2)
    {
        BezierParams customParams(x1, y1, x2, y2);
        SetInterpolator(customParams);
    }

    /**
     * @brief Gets the current interpolator.
     *
     * @return Pointer to the current interpolator.
     * @since 1.0
     * @version 1.0
     */
    Interpolator* GetInterpolator() const
    {
        return interpolator_;

    }

protected:
    AnimatorCallback* callback_;
    UIView* view_;
    uint8_t state_;
    uint32_t period_;
    bool repeat_;
    uint32_t runTime_;
    uint32_t lastRunTime_;

    Interpolator* interpolator_;

    /** @brief 触发开始事件 */
    void triggerStartEvent();

    /** @brief 触发更新事件 */
    void triggerUpdateEvent(float progress);

    /** @brief 触发完成事件 */
    void triggerStopEvent();

    /** @brief 触发重复事件 */
    void triggerRepeatEvent();

private:

    void resetRepeatCounter()
    {
        repeatCounter_ = 0;
    }

    uint32_t startDelay_ = 0;
    int repeatCount_ = 0;
    OHOS::RepeatMode repeatMode_ = OHOS::RepeatMode::NONE;
    int repeatCounter_ = 0;
};
} // namespace OHOS

#endif
