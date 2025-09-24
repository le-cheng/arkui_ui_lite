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

#include "ui_test_property_animator.h"
#include "animator/interpolator.h"
#include "common/screen.h"
#include "components/ui_label.h"
#include "core/render_manager.h"
#include "gfx_utils/color.h"
#include "test_resource_config.h"
#include "themes/theme_manager.h"
#include <cstdio>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

namespace OHOS {
namespace {
const int16_t LABEL_HEIGHT = 29;
const int16_t BUTTON_WIDTH = BUTTON_WIDHT3;
const int16_t BUTTON_HEIGHT = BUTTON_HEIGHT3;
const int16_t DELTA_X_COORDINATE = 5;
const int16_t DELTA_Y_COORDINATE = 12;
const int16_t TEST_IMAGE_WIDTH = 96;
const int16_t TEST_IMAGE_HEIGHT = 96;
const uint32_t DEFAULT_ANIMATION_DURATION = 2000; // 2秒
} // namespace

PropertyAnimator* PropertyAnimatorTestCallback::createXAnimation(float startX, float endX, uint32_t duration)
{
    if (!targetView_) {
        return nullptr;
    }

    // 创建 X 坐标属性 - 使用新的构造函数
    auto* xProperty = new AnimatableProperty(targetView_, AnimationProperty::TRANSLATE_X);

    properties_.push_back(static_cast<void*>(xProperty));

    // 创建动画器
    auto* animator = new PropertyAnimator(xProperty, startX, endX, duration);
    animators_.push_back(animator);

    return animator;
}

PropertyAnimator* PropertyAnimatorTestCallback::createXAnimationWithEasing(float startX,
                                                                           float endX,
                                                                           uint32_t duration,
                                                                           EasingType easingType)
{
    auto* animator = createXAnimation(startX, endX, duration);
    if (animator) {
        // 使用新的重载方法直接设置缓动函数类型
        animator->SetInterpolator(easingType);
    }
    return animator;
}

PropertyAnimator* PropertyAnimatorTestCallback::createYAnimation(float startY, float endY, uint32_t duration)
{
    if (!targetView_) {
        return nullptr;
    }

    // 创建 Y 坐标属性
    auto* yProperty = new AnimatableProperty(targetView_, AnimationProperty::TRANSLATE_Y);

    properties_.push_back(static_cast<void*>(yProperty));

    // 创建动画器
    auto* animator = new PropertyAnimator(yProperty, startY, endY, duration);
    animators_.push_back(animator);

    return animator;
}

PropertyAnimator* PropertyAnimatorTestCallback::createYAnimationWithEasing(float startY,
                                                                           float endY,
                                                                           uint32_t duration,
                                                                           EasingType easingType)
{
    auto* animator = createYAnimation(startY, endY, duration);
    if (animator) {
        // 使用新的重载方法直接设置缓动函数类型
        animator->SetInterpolator(easingType);
    }
    return animator;
}

PropertyAnimator*
    PropertyAnimatorTestCallback::createWidthAnimation(float startWidth, float endWidth, uint32_t duration)
{
    if (!targetView_) {
        return nullptr;
    }

    // 创建宽度属性
    auto* widthProperty = new AnimatableProperty(targetView_, AnimationProperty::WIDTH);

    properties_.push_back(static_cast<void*>(widthProperty));

    // 创建动画器
    auto* animator = new PropertyAnimator(widthProperty, startWidth, endWidth, duration);
    animators_.push_back(animator);

    return animator;
}

PropertyAnimator*
    PropertyAnimatorTestCallback::createHeightAnimation(float startHeight, float endHeight, uint32_t duration)
{
    if (!targetView_) {
        return nullptr;
    }

    // 创建高度属性
    auto* heightProperty = new AnimatableProperty(targetView_, AnimationProperty::HEIGHT);

    properties_.push_back(static_cast<void*>(heightProperty));

    // 创建动画器
    auto* animator = new PropertyAnimator(heightProperty, startHeight, endHeight, duration);
    animators_.push_back(animator);

    return animator;
}

PropertyAnimator*
    PropertyAnimatorTestCallback::createOpacityAnimation(float startOpacity, float endOpacity, uint32_t duration)
{
    if (!targetView_) {
        return nullptr;
    }

    // 创建透明度属性
    auto* opacityProperty = new AnimatableProperty(targetView_, AnimationProperty::OPACITY);

    properties_.push_back(static_cast<void*>(opacityProperty));

    // 创建动画器
    auto* animator = new PropertyAnimator(opacityProperty, startOpacity, endOpacity, duration);
    animators_.push_back(animator);

    return animator;
}

void PropertyAnimatorTestCallback::Callback(UIView* view)
{
    // 这个回调在动画过程中会被调用
    // 具体的属性更新由各个 PropertyAnimator 内部处理
    if (view) {
        view->Invalidate();
    }
}

// UITestPropertyAnimator 实现
void UITestPropertyAnimator::SetUp()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    if (container_ == nullptr) {
        container_ = new UIScrollView();
        container_->Resize(Screen::GetInstance().GetWidth(), Screen::GetInstance().GetHeight() - BACK_BUTTON_HEIGHT);

        uiViewGroupFrame_ = new UIViewGroup();
        uiViewGroupFrame_->SetStyle(STYLE_BORDER_COLOR, Color::White().full);
        uiViewGroupFrame_->SetStyle(STYLE_BORDER_OPA, HALF_OPA_OPAQUE);
        uiViewGroupFrame_->SetStyle(STYLE_BORDER_WIDTH, VIEW_STYLE_BORDER_WIDTH);
        uiViewGroupFrame_->SetStyle(STYLE_BORDER_RADIUS, VIEW_STYLE_BORDER_RADIUS);
        uiViewGroupFrame_->SetStyle(STYLE_BACKGROUND_OPA, 0);
        uiViewGroupFrame_->SetPosition(VIEW_DISTANCE_TO_LEFT_SIDE2, VIEW_DISTANCE_TO_TOP_SIDE);
        container_->Add(uiViewGroupFrame_);

        UILabel* label = new UILabel();
        container_->Add(label);
        label->SetPosition(TEXT_DISTANCE_TO_LEFT_SIDE, TEXT_DISTANCE_TO_TOP_SIDE, 264, 48);
        label->SetText("PropertyAnimator 测试");
        label->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);

        // 创建测试图像
        testImage_ = new UIImageView();
        testImage_->SetSrc(RED_IMAGE_PATH);
        testImage_->SetPosition(10, 10);
        testImage_->Resize(TEST_IMAGE_WIDTH, TEST_IMAGE_HEIGHT);
        testImage_->SetStyle(STYLE_BACKGROUND_COLOR, Color::Red().full);
        testImage_->SetStyle(STYLE_BACKGROUND_OPA, 255);
        uiViewGroupFrame_->Add(testImage_);

        // 创建测试回调
        testCallback_ = new PropertyAnimatorTestCallback(testImage_);

        uiViewGroupFrame_->Resize(Screen::GetInstance().GetWidth() - VIEW_DISTANCE_TO_LEFT_SIDE,
                                  testImage_->GetHeight() + 100);
    }

    if (scroll_ == nullptr) {
        scroll_ = new UIScrollView();
        uint16_t y = uiViewGroupFrame_->GetY() + uiViewGroupFrame_->GetHeight() + 20;
        scroll_->SetPosition(0, y, Screen::GetInstance().GetWidth(), Screen::GetInstance().GetHeight() - y - 64);
        container_->Add(scroll_);
        positionX_ = 0;
    }
}

void UITestPropertyAnimator::TearDown()
{
    // 取消注册FPS监听器
    if (fpsLabel_ != nullptr) {
        RenderManager::GetInstance().RegisterFPSChangedListener(nullptr);
    }

    DeleteChildren(container_);
    container_ = nullptr;
    testImage_ = nullptr;
    scroll_ = nullptr;
    delete testCallback_;
    testCallback_ = nullptr;
    uiViewGroupFrame_ = nullptr;
    fpsLabel_ = nullptr;
    currentAnimator_ = nullptr;
}

const UIView* UITestPropertyAnimator::GetTestView()
{
    UIKitPropertyAnimatorTestBasic001();
    UIKitPropertyAnimatorTestPosition002();
    UIKitPropertyAnimatorTestSize003();
    UIKitPropertyAnimatorTestOpacity004();
    UIKitPropertyAnimatorTestChain005();
    UIKitPropertyAnimatorTestConcurrent006();
    UIKitPropertyAnimatorTestControl007();
    UIKitPropertyAnimatorTestFPS008();
    return container_;
}

void UITestPropertyAnimator::SetUpLabel(const char* title, int16_t x, int16_t y)
{
    UILabel* label = GetTitleLabel(title);
    scroll_->Add(label);
    label->SetPosition(x, y, 288, LABEL_HEIGHT);
}

void UITestPropertyAnimator::SetUpButton(UILabelButton* btn, const char* title, int16_t x, int16_t y)
{
    if (btn == nullptr) {
        return;
    }
    scroll_->Add(btn);
    btn->SetPosition(x, y, BUTTON_WIDHT3, BUTTON_HEIGHT3);
    btn->SetText(title);
    btn->SetFont(DEFAULT_VECTOR_FONT_FILENAME, BUTTON_LABEL_SIZE);
    btn->SetOnClickListener(this);
    btn->SetStyleForState(STYLE_BORDER_RADIUS, BUTTON_STYLE_BORDER_RADIUS_VALUE, UIButton::RELEASED);
    btn->SetStyleForState(STYLE_BORDER_RADIUS, BUTTON_STYLE_BORDER_RADIUS_VALUE, UIButton::PRESSED);
    btn->SetStyleForState(STYLE_BORDER_RADIUS, BUTTON_STYLE_BORDER_RADIUS_VALUE, UIButton::INACTIVE);
    btn->SetStyleForState(STYLE_BACKGROUND_COLOR, BUTTON_STYLE_BACKGROUND_COLOR_VALUE, UIButton::RELEASED);
    btn->SetStyleForState(STYLE_BACKGROUND_COLOR, BUTTON_STYLE_BACKGROUND_COLOR_VALUE, UIButton::PRESSED);
    btn->SetStyleForState(STYLE_BACKGROUND_COLOR, BUTTON_STYLE_BACKGROUND_COLOR_VALUE, UIButton::INACTIVE);
    scroll_->Invalidate();
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestBasic001()
{
    basicTestBtn_ = new UILabelButton();
    positionTestBtn_ = new UILabelButton();
    linearEasingBtn_ = new UILabelButton();
    quadEaseInBtn_ = new UILabelButton();
    quadEaseOutBtn_ = new UILabelButton();
    backEasingBtn_ = new UILabelButton();
    circEasingBtn_ = new UILabelButton();

    positionX_ = TEXT_DISTANCE_TO_LEFT_SIDE;
    positionY_ = 0;
    SetUpLabel("基本功能测试：", positionX_, positionY_);
    positionY_ += LABEL_HEIGHT + DELTA_X_COORDINATE;
    SetUpButton(basicTestBtn_, "基本动画", positionX_, positionY_);
    positionX_ += BUTTON_WIDTH + DELTA_Y_COORDINATE;
    SetUpButton(positionTestBtn_, "位置动画", positionX_, positionY_);

    // 缓动函数测试按钮
    positionX_ = TEXT_DISTANCE_TO_LEFT_SIDE;
    positionY_ += BUTTON_HEIGHT + DELTA_Y_COORDINATE;
    SetUpLabel("缓动函数测试：", positionX_, positionY_);
    positionY_ += LABEL_HEIGHT + DELTA_X_COORDINATE;
    SetUpButton(linearEasingBtn_, "线性缓动", positionX_, positionY_);
    positionX_ += BUTTON_WIDTH + DELTA_Y_COORDINATE;
    SetUpButton(quadEaseInBtn_, "二次缓入", positionX_, positionY_);

    positionX_ = TEXT_DISTANCE_TO_LEFT_SIDE;
    positionY_ += BUTTON_HEIGHT + DELTA_Y_COORDINATE;
    SetUpButton(quadEaseOutBtn_, "二次缓出", positionX_, positionY_);
    positionX_ += BUTTON_WIDTH + DELTA_Y_COORDINATE;
    SetUpButton(backEasingBtn_, "弹性缓动", positionX_, positionY_);

    positionX_ = TEXT_DISTANCE_TO_LEFT_SIDE;
    positionY_ += BUTTON_HEIGHT + DELTA_Y_COORDINATE;
    SetUpButton(circEasingBtn_, "圆形缓动", positionX_, positionY_);
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestPosition002()
{
    // 位置测试按钮已在基本测试中创建
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestSize003()
{
    sizeTestBtn_ = new UILabelButton();

    positionX_ = TEXT_DISTANCE_TO_LEFT_SIDE;
    positionY_ += BUTTON_HEIGHT + DELTA_Y_COORDINATE;
    SetUpLabel("尺寸动画测试：", positionX_, positionY_);
    positionY_ += LABEL_HEIGHT + DELTA_X_COORDINATE;
    SetUpButton(sizeTestBtn_, "尺寸动画", positionX_, positionY_);
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestOpacity004()
{
    opacityTestBtn_ = new UILabelButton();

    positionX_ += BUTTON_WIDTH + DELTA_Y_COORDINATE;
    SetUpButton(opacityTestBtn_, "透明度动画", positionX_, positionY_);
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestChain005()
{
    chainTestBtn_ = new UILabelButton();

    positionX_ = TEXT_DISTANCE_TO_LEFT_SIDE;
    positionY_ += BUTTON_HEIGHT + DELTA_Y_COORDINATE;
    SetUpLabel("链式动画测试：", positionX_, positionY_);
    positionY_ += LABEL_HEIGHT + DELTA_X_COORDINATE;
    SetUpButton(chainTestBtn_, "链式动画", positionX_, positionY_);
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestConcurrent006()
{
    concurrentTestBtn_ = new UILabelButton();

    positionX_ += BUTTON_WIDTH + DELTA_Y_COORDINATE;
    SetUpButton(concurrentTestBtn_, "并发动画", positionX_, positionY_);
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestControl007()
{
    startBtn_ = new UILabelButton();
    pauseBtn_ = new UILabelButton();
    stopBtn_ = new UILabelButton();
    resetBtn_ = new UILabelButton();

    positionX_ = TEXT_DISTANCE_TO_LEFT_SIDE;
    positionY_ += BUTTON_HEIGHT + DELTA_Y_COORDINATE;
    SetUpLabel("动画控制：", positionX_, positionY_);
    positionY_ += LABEL_HEIGHT + DELTA_X_COORDINATE;
    SetUpButton(startBtn_, "开始", positionX_, positionY_);
    positionX_ += BUTTON_WIDTH + DELTA_Y_COORDINATE;
    SetUpButton(pauseBtn_, "暂停", positionX_, positionY_);

    positionX_ = TEXT_DISTANCE_TO_LEFT_SIDE;
    positionY_ += BUTTON_HEIGHT + DELTA_Y_COORDINATE;
    SetUpButton(stopBtn_, "停止", positionX_, positionY_);
    positionX_ += BUTTON_WIDTH + DELTA_Y_COORDINATE;
    SetUpButton(resetBtn_, "重置", positionX_, positionY_);
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestFPS008()
{
    fpsLabel_ = new UILabel();
    fpsLabel_->SetPosition(Screen::GetInstance().GetWidth() - 90, TEXT_DISTANCE_TO_TOP_SIDE, 90,
                           TITLE_LABEL_DEFAULT_HEIGHT);
    fpsLabel_->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    fpsLabel_->SetText("FPS: 0");
    fpsLabel_->SetStyle(STYLE_TEXT_COLOR, Color::White().full);
    fpsLabel_->SetStyle(STYLE_BACKGROUND_COLOR, Color::Black().full);
    fpsLabel_->SetStyle(STYLE_BACKGROUND_OPA, 128);

    // 注册FPS监听器
    RenderManager::GetInstance().RegisterFPSChangedListener(this);

    container_->Add(fpsLabel_);
    fpsLabel_->Invalidate();
}

bool UITestPropertyAnimator::OnClick(UIView& view, const ClickEvent& event)
{
    if (!testCallback_ || !testImage_) {
        return false;
    }

    if (&view == basicTestBtn_) {
        // 基本动画测试：简单的X坐标移动
        std::cout << "[PropertyAnimator] 开始基本动画测试" << std::endl;
        currentAnimator_ = testCallback_->createXAnimation(10, 200, DEFAULT_ANIMATION_DURATION);
        if (currentAnimator_) {
            currentAnimator_->Start();
        }
    } else if (&view == positionTestBtn_) {
        // 位置动画测试：X和Y坐标同时移动
        std::cout << "[PropertyAnimator] 开始位置动画测试" << std::endl;
        auto* xAnimator = testCallback_->createXAnimation(10, 250, DEFAULT_ANIMATION_DURATION);
        auto* yAnimator = testCallback_->createYAnimation(10, 80, DEFAULT_ANIMATION_DURATION);
        if (xAnimator && yAnimator) {
            xAnimator->Start();
            yAnimator->Start();
        }
        currentAnimator_ = xAnimator; // 保存一个用于控制
    } else if (&view == sizeTestBtn_) {
        // 尺寸动画测试
        std::cout << "[PropertyAnimator] 开始尺寸动画测试" << std::endl;
        auto* widthAnimator =
            testCallback_->createWidthAnimation(TEST_IMAGE_WIDTH, TEST_IMAGE_WIDTH * 2, DEFAULT_ANIMATION_DURATION);
        auto* heightAnimator =
            testCallback_->createHeightAnimation(TEST_IMAGE_HEIGHT, TEST_IMAGE_HEIGHT * 2, DEFAULT_ANIMATION_DURATION);
        if (widthAnimator && heightAnimator) {
            widthAnimator->Start();
            heightAnimator->Start();
        }
        currentAnimator_ = widthAnimator;
    } else if (&view == opacityTestBtn_) {
        // 透明度动画测试
        std::cout << "[PropertyAnimator] 开始透明度动画测试" << std::endl;
        auto* opacityAnimator = testCallback_->createOpacityAnimation(255, 100, DEFAULT_ANIMATION_DURATION);
        if (opacityAnimator) {
            opacityAnimator->Start();
        }
    } else if (&view == chainTestBtn_) {
        // 链式动画测试：先移动X，再移动Y
        std::cout << "[PropertyAnimator] 开始链式动画测试" << std::endl;
        auto* xAnimator = testCallback_->createXAnimation(10, 200, DEFAULT_ANIMATION_DURATION / 2);
        if (xAnimator) {
            xAnimator->Start();
            // 注意：这里简化处理，实际应该在第一个动画完成后启动第二个
        }
        currentAnimator_ = xAnimator;
    } else if (&view == concurrentTestBtn_) {
        // 并发动画测试：同时进行多种动画
        std::cout << "[PropertyAnimator] 开始并发动画测试" << std::endl;
        auto* xAnimator = testCallback_->createXAnimation(10, 200, DEFAULT_ANIMATION_DURATION);
        auto* yAnimator = testCallback_->createYAnimation(10, 80, DEFAULT_ANIMATION_DURATION);
        auto* widthAnimator =
            testCallback_->createWidthAnimation(TEST_IMAGE_WIDTH, TEST_IMAGE_WIDTH * 1.5, DEFAULT_ANIMATION_DURATION);
        auto* opacityAnimator = testCallback_->createOpacityAnimation(255, 150, DEFAULT_ANIMATION_DURATION);

        if (xAnimator)
            xAnimator->Start();
        if (yAnimator)
            yAnimator->Start();
        if (widthAnimator)
            widthAnimator->Start();
        if (opacityAnimator)
            opacityAnimator->Start();

        currentAnimator_ = xAnimator;
    } else if (&view == startBtn_) {
        // 开始动画
        if (currentAnimator_) {
            std::cout << "[PropertyAnimator] 开始动画" << std::endl;
            currentAnimator_->Start();
        }
    } else if (&view == pauseBtn_) {
        // 暂停动画
        if (currentAnimator_) {
            std::cout << "[PropertyAnimator] 暂停动画" << std::endl;
            currentAnimator_->Pause();
        }
    } else if (&view == stopBtn_) {
        // 停止动画
        if (currentAnimator_) {
            std::cout << "[PropertyAnimator] 停止动画" << std::endl;
            currentAnimator_->Stop();
        }
    } else if (&view == resetBtn_) {
        // 重置测试图像位置和大小
        std::cout << "[PropertyAnimator] 重置测试图像" << std::endl;
        if (testImage_) {
            testImage_->SetPosition(10, 10);
            testImage_->Resize(TEST_IMAGE_WIDTH, TEST_IMAGE_HEIGHT);
            testImage_->SetStyle(STYLE_BACKGROUND_OPA, 255);
            testImage_->Invalidate();
        }
    } else if (&view == linearEasingBtn_) {
        UIKitPropertyAnimatorTestLinearEasing();
    } else if (&view == quadEaseInBtn_) {
        UIKitPropertyAnimatorTestQuadEaseIn();
    } else if (&view == quadEaseOutBtn_) {
        UIKitPropertyAnimatorTestQuadEaseOut();
    } else if (&view == backEasingBtn_) {
        UIKitPropertyAnimatorTestBackEasing();
    } else if (&view == circEasingBtn_) {
        UIKitPropertyAnimatorTestCircEasing();
    }

    container_->Invalidate();
    return true;
}

void UITestPropertyAnimator::OnFPSChanged(float newFPS)
{
    if (fpsLabel_ != nullptr) {
        char buf[20];
        snprintf(buf, sizeof(buf), "FPS: %.1f", newFPS);
        fpsLabel_->SetText(buf);
        fpsLabel_->Invalidate();
    }
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestLinearEasing()
{
    if (!testCallback_ || !testImage_) {
        return;
    }

    // 创建线性缓动的X轴移动动画
    auto* animator = testCallback_->createXAnimationWithEasing(testImage_->GetX(), testImage_->GetX() + 200, 2000,
                                                               EasingType::LINEAR);

    if (animator) {
        animator->Start();
        std::cout << "开始线性缓动动画测试" << std::endl;
    }
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestQuadEaseIn()
{
    if (!testCallback_ || !testImage_) {
        return;
    }

    // 创建二次缓入的Y轴移动动画
    auto* animator = testCallback_->createYAnimationWithEasing(testImage_->GetY(), testImage_->GetY() + 150, 2000,
                                                               EasingType::QUAD_EASE_IN);

    if (animator) {
        animator->Start();
        std::cout << "开始二次缓入动画测试" << std::endl;
    }
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestQuadEaseOut()
{
    if (!testCallback_ || !testImage_) {
        return;
    }

    // 创建二次缓出的X轴移动动画
    auto* animator = testCallback_->createXAnimationWithEasing(testImage_->GetX(), testImage_->GetX() - 200, 2000,
                                                               EasingType::QUAD_EASE_OUT);

    if (animator) {
        animator->Start();
        std::cout << "开始二次缓出动画测试" << std::endl;
    }
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestBackEasing()
{
    if (!testCallback_ || !testImage_) {
        return;
    }

    // 创建弹性缓动的Y轴移动动画
    auto* animator = testCallback_->createYAnimationWithEasing(testImage_->GetY(), testImage_->GetY() - 150, 2500,
                                                               EasingType::BACK_EASE_OUT);

    if (animator) {
        animator->Start();
        std::cout << "开始弹性缓动动画测试" << std::endl;
    }
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestCircEasing()
{
    if (!testCallback_ || !testImage_) {
        return;
    }

    // 创建圆形缓动的组合动画
    auto* xAnimator = testCallback_->createXAnimationWithEasing(testImage_->GetX(), testImage_->GetX() + 100, 3000,
                                                                EasingType::CIRC_EASE_IN_OUT);

    auto* yAnimator = testCallback_->createYAnimationWithEasing(testImage_->GetY(), testImage_->GetY() + 100, 3000,
                                                                EasingType::CIRC_EASE_IN_OUT);

    if (xAnimator && yAnimator) {
        xAnimator->Start();
        yAnimator->Start();
        std::cout << "开始圆形缓动组合动画测试" << std::endl;
    }
}

} // namespace OHOS