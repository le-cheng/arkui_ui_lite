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
#include "animator/view_property_animator.h"
#include "animator/animation_group.h"
#include "components/ui_label_button.h"
#include "components/ui_scroll_view.h"
#include "components/ui_view_group.h"
#include "components/ui_image_view.h"
#include "components/ui_label.h"
#include "ui_test.h"

namespace OHOS {

/**
 * @brief 属性动画测试回调类
 */
class PropertyAnimatorTestCallback : public PropertyAnimatorCallback {
public:
    PropertyAnimatorTestCallback() : updateCount_(0) {}
    
    void OnUpdate(UIView* view, float fraction) override
    {
        (void)fraction;
        updateCount_++;
        if (view != nullptr) {
            view->Invalidate();
        }
    }
    
    void OnStart(UIView* view) override
    {
        (void)view;
        updateCount_ = 0;
    }
    
    void OnEnd(UIView* view) override
    {
        if (view != nullptr) {
            view->Invalidate();
        }
    }
    
    uint32_t GetUpdateCount() const { return updateCount_; }
    
private:
    uint32_t updateCount_;
};

/**
 * @brief 动画组合测试回调类
 */
class AnimationGroupTestCallback : public AnimationGroupCallback {
public:
    AnimationGroupTestCallback() : groupStarted_(false), groupEnded_(false), childCount_(0) {}
    
    void OnGroupStart() override
    {
        groupStarted_ = true;
        groupEnded_ = false;
        childCount_ = 0;
    }
    
    void OnGroupEnd() override
    {
        groupEnded_ = true;
    }
    
    void OnChildStart(Animator* animator) override
    {
        (void)animator;
        childCount_++;
    }
    
    void OnChildEnd(Animator* animator) override
    {
        (void)animator;
        // 子动画结束处理
    }
    
    bool IsGroupStarted() const { return groupStarted_; }
    bool IsGroupEnded() const { return groupEnded_; }
    uint32_t GetChildCount() const { return childCount_; }
    
private:
    bool groupStarted_;
    bool groupEnded_;
    uint32_t childCount_;
};

class UITestPropertyAnimator : public UITest, public UIView::OnClickListener {
public:
    UITestPropertyAnimator() {}
    ~UITestPropertyAnimator() {}
    void SetUp() override;
    void TearDown() override;
    const UIView* GetTestView() override;
    
    /**
     * @brief 测试透明度动画
     */
    void UIKitPropertyAnimatorTestAlpha001();
    
    /**
     * @brief 测试位移动画
     */
    void UIKitPropertyAnimatorTestTranslation002();
    
    /**
     * @brief 测试尺寸动画
     */
    void UIKitPropertyAnimatorTestSize003();
    
    /**
     * @brief 测试并行动画组合
     */
    void UIKitPropertyAnimatorTestParallel004();
    
    /**
     * @brief 测试顺序动画组合
     */
    void UIKitPropertyAnimatorTestSequential005();
    
    /**
     * @brief 测试缓动函数
     */
    void UIKitPropertyAnimatorTestEasing006();
    
    bool OnClick(UIView& view, const ClickEvent& event);
    
private:
    void SetUpLabel(const char* title, int16_t x, int16_t y);
    void SetUpButton(UILabelButton* btn, const char* title, int16_t x, int16_t y);
    
    UIScrollView* container_ = nullptr;
    UIScrollView* scroll_ = nullptr;
    UIViewGroup* uiViewGroupFrame_ = nullptr;
    UIImageView* testImage_ = nullptr;
    UILabel* testLabel_ = nullptr;
    
    // 测试按钮
    UILabelButton* alphaBtn_ = nullptr;
    UILabelButton* translationXBtn_ = nullptr;
    UILabelButton* translationYBtn_ = nullptr;
    UILabelButton* sizeBtn_ = nullptr;
    UILabelButton* parallelBtn_ = nullptr;
    UILabelButton* sequentialBtn_ = nullptr;
    UILabelButton* easingBtn_ = nullptr;
    UILabelButton* stopBtn_ = nullptr;
    
    // 属性动画器
    ViewPropertyAnimator* viewAnimator_ = nullptr;
    ParallelAnimationGroup* parallelGroup_ = nullptr;
    SequentialAnimationGroup* sequentialGroup_ = nullptr;
    
    // 测试回调
    PropertyAnimatorTestCallback* propertyCallback_ = nullptr;
    AnimationGroupTestCallback* groupCallback_ = nullptr;
    
    // 布局参数
    int16_t positionX_ = 0;
    int16_t positionY_ = 0;
};

} // namespace OHOS

#endif // UI_TEST_PROPERTY_ANIMATOR_H