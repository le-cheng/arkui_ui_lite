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

#ifndef UI_TEST_PROPERTY_ANIMATOR_H
#define UI_TEST_PROPERTY_ANIMATOR_H

#include "animator/property_animator.h"
#include "animator/interpolator.h"
#include "components/ui_image_view.h"
#include "components/ui_label.h"
#include "components/ui_label_button.h"
#include "components/ui_scroll_view.h"
#include "gfx_utils/sys_info.h"
#include "ui_test.h"
#include <vector>

namespace OHOS {

/**
 * @brief PropertyAnimator 测试回调类
 *
 * 用于测试 PropertyAnimator 的各种功能，包括：
 * - 位置动画（X、Y坐标）
 * - 尺寸动画（宽度、高度）
 * - 透明度动画
 * - 颜色动画
 */
class PropertyAnimatorTestCallback : public AnimatorCallback {
public:
    /**
     * @brief 构造函数
     * @param view 目标视图
     */
    PropertyAnimatorTestCallback(UIView* view) : targetView_(view) {}

    /**
     * @brief 析构函数
     */
    virtual ~PropertyAnimatorTestCallback() {
        // 清理所有动画器
        for (auto* animator : animators_) {
            delete animator;
        }
        animators_.clear();

        // 清理所有属性
        for (auto* property : properties_) {
            delete property;
        }
        properties_.clear();
    }

    /**
     * @brief 创建位置X动画
     * @param startX 起始X坐标
     * @param endX 结束X坐标
     * @param duration 持续时间（毫秒）
     * @return PropertyAnimator指针
     */
    PropertyAnimator* createXAnimation(float startX, float endX, uint32_t duration);

    /**
     * @brief 创建位置Y动画
     * @param startY 起始Y坐标
     * @param endY 结束Y坐标
     * @param duration 持续时间（毫秒）
     * @return PropertyAnimator指针
     */
    PropertyAnimator* createYAnimation(float startY, float endY, uint32_t duration);

    /**
     * @brief 创建宽度动画
     * @param startWidth 起始宽度
     * @param endWidth 结束宽度
     * @param duration 持续时间（毫秒）
     * @return PropertyAnimator指针
     */
    PropertyAnimator* createWidthAnimation(float startWidth, float endWidth, uint32_t duration);

    /**
     * @brief 创建高度动画
     * @param startHeight 起始高度
     * @param endHeight 结束高度
     * @param duration 持续时间（毫秒）
     * @return PropertyAnimator指针
     */
    PropertyAnimator* createHeightAnimation(float startHeight, float endHeight, uint32_t duration);

    /**
     * @brief 创建透明度动画
     * @param startOpacity 起始透明度（0-255）
     * @param endOpacity 结束透明度（0-255）
     * @param duration 持续时间（毫秒）
     * @return PropertyAnimator指针
     */
    PropertyAnimator* createOpacityAnimation(float startOpacity, float endOpacity, uint32_t duration);

    /**
     * @brief 带缓动函数的动画创建方法
     */
    PropertyAnimator* createXAnimationWithEasing(float startX, float endX, uint32_t duration, EasingType easingType);
    PropertyAnimator* createYAnimationWithEasing(float startY, float endY, uint32_t duration, EasingType easingType);

    /**
     * @brief AnimatorCallback 接口实现
     * @param view UI视图
     */
    void Callback(UIView* view) override;

private:
    /** @brief 目标视图 */
    UIView* targetView_;
    /** @brief 动画器列表 */
    std::vector<Animator*> animators_;
    /** @brief 属性列表 */
    std::vector<void*> properties_;
};

/**
 * @brief PropertyAnimator UI 测试类
 *
 * 提供完整的 PropertyAnimator 功能测试，包括：
 * - 基本属性动画测试
 * - 链式动画测试
 * - 并发动画测试
 * - 动画控制测试（开始、暂停、停止）
 * - 性能测试
 */
class UITestPropertyAnimator : public UITest, public UIView::OnClickListener, public SysInfo::OnFPSChangedListener {
public:
    UITestPropertyAnimator() {}
    ~UITestPropertyAnimator() {}

    void SetUp() override;
    void TearDown() override;
    const UIView* GetTestView() override;

    void SetUpButton(UILabelButton* btn, const char* title, int16_t x, int16_t y);
    void SetUpLabel(const char* title, int16_t x, int16_t y);

    bool OnClick(UIView& view, const ClickEvent& event) override;
    void OnFPSChanged(float newFPS) override;

    // 测试方法
    void UIKitPropertyAnimatorTestBasic001();      // 基本属性动画测试
    void UIKitPropertyAnimatorTestPosition002();   // 位置动画测试
    void UIKitPropertyAnimatorTestSize003();       // 尺寸动画测试
    void UIKitPropertyAnimatorTestOpacity004();    // 透明度动画测试
    void UIKitPropertyAnimatorTestChain005();      // 链式动画测试
    void UIKitPropertyAnimatorTestConcurrent006(); // 并发动画测试
    void UIKitPropertyAnimatorTestControl007();    // 动画控制测试
    void UIKitPropertyAnimatorTestFPS008();        // FPS 显示

    // 缓动函数测试方法
    void UIKitPropertyAnimatorTestLinearEasing();
    void UIKitPropertyAnimatorTestQuadEaseIn();
    void UIKitPropertyAnimatorTestQuadEaseOut();
    void UIKitPropertyAnimatorTestBackEasing();
    void UIKitPropertyAnimatorTestCircEasing();

private:
    /** @brief 主容器 */
    UIScrollView* container_ = nullptr;
    /** @brief 滚动容器 */
    UIScrollView* scroll_ = nullptr;
    /** @brief 测试图像视图 */
    UIImageView* testImage_ = nullptr;
    /** @brief 测试回调 */
    PropertyAnimatorTestCallback* testCallback_ = nullptr;
    /** @brief 视图组框架 */
    UIViewGroup* uiViewGroupFrame_ = nullptr;

    // 按钮控件
    UILabelButton* basicTestBtn_ = nullptr;
    UILabelButton* positionTestBtn_ = nullptr;

    // 缓动函数测试按钮
    UILabelButton* linearEasingBtn_ = nullptr;
    UILabelButton* quadEaseInBtn_ = nullptr;
    UILabelButton* quadEaseOutBtn_ = nullptr;
    UILabelButton* backEasingBtn_ = nullptr;
    UILabelButton* circEasingBtn_ = nullptr;
    UILabelButton* sizeTestBtn_ = nullptr;
    UILabelButton* opacityTestBtn_ = nullptr;
    UILabelButton* chainTestBtn_ = nullptr;
    UILabelButton* concurrentTestBtn_ = nullptr;
    UILabelButton* startBtn_ = nullptr;
    UILabelButton* pauseBtn_ = nullptr;
    UILabelButton* stopBtn_ = nullptr;
    UILabelButton* resetBtn_ = nullptr;

    /** @brief FPS 标签 */
    UILabel* fpsLabel_ = nullptr;

    /** @brief 当前动画器 */
    PropertyAnimator* currentAnimator_ = nullptr;

    /** @brief 位置坐标 */
    int16_t positionX_ = 0;
    int16_t positionY_ = 0;
};

} // namespace OHOS

#endif // UI_TEST_PROPERTY_ANIMATOR_H