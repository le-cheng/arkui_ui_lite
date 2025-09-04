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
#include "common/screen.h"
#include "test_resource_config.h"
#include <windows.h>

namespace OHOS {
namespace {
const int16_t LABEL_HEIGHT = 29;
const int16_t BUTTON_WIDTH = BUTTON_WIDHT3;
const int16_t BUTTON_HEIGHT = BUTTON_HEIGHT3;
const int16_t DELTA_X_COORDINATE = 5;
const int16_t DELTA_Y_COORDINATE = 12;
const int16_t TEST_IMAGE_WIDTH = 96;
const int16_t TEST_IMAGE_HEIGHT = 96;
const uint32_t ANIMATION_DURATION = 2000; // 2秒动画时长
} // namespace

void UITestPropertyAnimator::SetUp()
{
    printf("UITestPropertyAnimator::%s", __func__);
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

        // 创建标题标签
        UILabel* titleLabel = new UILabel();
        container_->Add(titleLabel);
        titleLabel->SetPosition(TEXT_DISTANCE_TO_LEFT_SIDE, TEXT_DISTANCE_TO_TOP_SIDE, 264, 48);
        titleLabel->SetText("属性动画效果测试");
        titleLabel->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);

        // 创建测试图片
        testImage_ = new UIImageView();
        testImage_->SetSrc(BLUE_IMAGE_PATH);
        testImage_->SetPosition(50, 5, TEST_IMAGE_WIDTH, TEST_IMAGE_HEIGHT);
        uiViewGroupFrame_->Add(testImage_);

        // 创建测试标签
        testLabel_ = new UILabel();
        testLabel_->SetPosition(200, 20, 100, 30);
        testLabel_->SetText("测试标签");
        testLabel_->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
        testLabel_->SetStyle(STYLE_BACKGROUND_COLOR, Color::Blue().full);
        testLabel_->SetStyle(STYLE_BACKGROUND_OPA, OPA_OPAQUE);
        uiViewGroupFrame_->Add(testLabel_);

        uiViewGroupFrame_->Resize(Screen::GetInstance().GetWidth() - VIEW_DISTANCE_TO_LEFT_SIDE,
                                  TEST_IMAGE_HEIGHT + 20);

        // 创建属性动画器
        viewAnimator_ = new ViewPropertyAnimator(testImage_);

        // 创建动画组合
        parallelGroup_ = new ParallelAnimationGroup();
        sequentialGroup_ = new SequentialAnimationGroup();

        // 创建回调对象
        propertyCallback_ = new PropertyAnimatorTestCallback();
        groupCallback_ = new AnimationGroupTestCallback();

        parallelGroup_->SetAnimationGroupCallback(groupCallback_);
        sequentialGroup_->SetAnimationGroupCallback(groupCallback_);
    }

    if (scroll_ == nullptr) {
        scroll_ = new UIScrollView();
        uint16_t y = uiViewGroupFrame_->GetY() + uiViewGroupFrame_->GetHeight() + 20;
        scroll_->SetPosition(0, y, Screen::GetInstance().GetWidth(),
                             Screen::GetInstance().GetHeight() - y - 64);
        container_->Add(scroll_);
        positionX_ = 0;
        positionY_ = 0;
    }
}

void UITestPropertyAnimator::TearDown()
{
    // 停止所有动画
    if (viewAnimator_ != nullptr) {
        viewAnimator_->StopAllAnimations();
        delete viewAnimator_;
        viewAnimator_ = nullptr;
    }

    if (parallelGroup_ != nullptr) {
        parallelGroup_->Stop();
        delete parallelGroup_;
        parallelGroup_ = nullptr;
    }

    if (sequentialGroup_ != nullptr) {
        sequentialGroup_->Stop();
        delete sequentialGroup_;
        sequentialGroup_ = nullptr;
    }

    delete propertyCallback_;
    propertyCallback_ = nullptr;

    delete groupCallback_;
    groupCallback_ = nullptr;

    DeleteChildren(container_);
    container_ = nullptr;
    testImage_ = nullptr;
    testLabel_ = nullptr;
    scroll_ = nullptr;
    uiViewGroupFrame_ = nullptr;
}

const UIView* UITestPropertyAnimator::GetTestView()
{
    UIKitPropertyAnimatorTestAlpha001();
    UIKitPropertyAnimatorTestTranslation002();
    UIKitPropertyAnimatorTestSize003();
    UIKitPropertyAnimatorTestParallel004();
    UIKitPropertyAnimatorTestSequential005();
    UIKitPropertyAnimatorTestEasing006();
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
    btn->SetPosition(x, y, BUTTON_WIDTH, BUTTON_HEIGHT);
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

void UITestPropertyAnimator::UIKitPropertyAnimatorTestAlpha001()
{
    alphaBtn_ = new UILabelButton();
    positionX_ = TEXT_DISTANCE_TO_LEFT_SIDE;
    positionY_ = 0;
    SetUpLabel("透明度动画测试：", positionX_, positionY_);
    positionY_ += LABEL_HEIGHT + DELTA_X_COORDINATE;
    SetUpButton(alphaBtn_, "透明度动画", positionX_, positionY_);
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestTranslation002()
{
    translationXBtn_ = new UILabelButton();
    translationYBtn_ = new UILabelButton();

    positionX_ = Screen::GetInstance().GetWidth() / 2 + TEXT_DISTANCE_TO_LEFT_SIDE;
    positionY_ = 0;
    SetUpLabel("位移动画测试：", positionX_, positionY_);
    positionY_ += LABEL_HEIGHT + DELTA_X_COORDINATE;
    SetUpButton(translationXBtn_, "X轴位移", positionX_, positionY_);
    positionX_ += BUTTON_WIDTH + DELTA_Y_COORDINATE;
    SetUpButton(translationYBtn_, "Y轴位移", positionX_, positionY_);
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestSize003()
{
    sizeBtn_ = new UILabelButton();

    positionX_ = TEXT_DISTANCE_TO_LEFT_SIDE;
    positionY_ = 74;
    SetUpLabel("尺寸动画测试：", positionX_, positionY_);
    positionY_ += LABEL_HEIGHT + DELTA_X_COORDINATE;
    SetUpButton(sizeBtn_, "尺寸动画", positionX_, positionY_);
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestParallel004()
{
    parallelBtn_ = new UILabelButton();

    positionX_ = Screen::GetInstance().GetWidth() / 2 + TEXT_DISTANCE_TO_LEFT_SIDE;
    positionY_ = 74;
    SetUpLabel("并行动画测试：", positionX_, positionY_);
    positionY_ += LABEL_HEIGHT + DELTA_X_COORDINATE;
    SetUpButton(parallelBtn_, "并行动画", positionX_, positionY_);
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestSequential005()
{
    sequentialBtn_ = new UILabelButton();

    positionX_ = TEXT_DISTANCE_TO_LEFT_SIDE;
    positionY_ = 148;
    SetUpLabel("顺序动画测试：", positionX_, positionY_);
    positionY_ += LABEL_HEIGHT + DELTA_X_COORDINATE;
    SetUpButton(sequentialBtn_, "顺序动画", positionX_, positionY_);
}

void UITestPropertyAnimator::UIKitPropertyAnimatorTestEasing006()
{
    easingBtn_ = new UILabelButton();
    stopBtn_ = new UILabelButton();

    positionX_ = Screen::GetInstance().GetWidth() / 2 + TEXT_DISTANCE_TO_LEFT_SIDE;
    positionY_ = 148;
    SetUpLabel("缓动函数测试：", positionX_, positionY_);
    positionY_ += LABEL_HEIGHT + DELTA_X_COORDINATE;
    SetUpButton(easingBtn_, "缓动动画", positionX_, positionY_);
    positionX_ += BUTTON_WIDTH + DELTA_Y_COORDINATE;
    SetUpButton(stopBtn_, "停止动画", positionX_, positionY_);
}

bool UITestPropertyAnimator::OnClick(UIView& view, const ClickEvent& event)
{
    (void)event;
    if (&view == alphaBtn_) {
        // 透明度动画：从完全不透明到半透明再到完全不透明
        PropertyAnimator<int16_t>* alphaAnimator = viewAnimator_->Alpha(255, 100, ANIMATION_DURATION);
        alphaAnimator->SetPropertyAnimatorCallback(propertyCallback_);
        alphaAnimator->SetEasingFunction(EasingEquation::SineEaseInOut);
        alphaAnimator->Start();

    } else if (&view == translationXBtn_) {
        // X轴位移动画：从当前位置移动200像素
        int16_t currentX = testImage_->GetX();
        PropertyAnimator<int16_t>* translationAnimator = viewAnimator_->TranslationX(currentX, currentX + 200, ANIMATION_DURATION);
        translationAnimator->SetPropertyAnimatorCallback(propertyCallback_);
        translationAnimator->SetEasingFunction(EasingEquation::BackEaseOut);
        translationAnimator->Start();

    } else if (&view == translationYBtn_) {
        // Y轴位移动画：从当前位置移动100像素
        int16_t currentY = testImage_->GetY();
        PropertyAnimator<int16_t>* translationAnimator = viewAnimator_->TranslationY(currentY, currentY + 100, ANIMATION_DURATION);
        translationAnimator->SetPropertyAnimatorCallback(propertyCallback_);
        translationAnimator->SetEasingFunction(EasingEquation::CircEaseInOut);
        translationAnimator->Start();

    } else if (&view == sizeBtn_) {
        // 尺寸动画：宽度从100变为150
        PropertyAnimator<int16_t>* widthAnimator = viewAnimator_->Width(TEST_IMAGE_WIDTH, TEST_IMAGE_WIDTH + 50, ANIMATION_DURATION);
        widthAnimator->SetPropertyAnimatorCallback(propertyCallback_);
        widthAnimator->SetEasingFunction(EasingEquation::QuadEaseInOut);
        widthAnimator->Start();

    } else if (&view == parallelBtn_) {
        // 并行动画：同时执行透明度和位移动画
        parallelGroup_->ClearAnimations();

        PropertyAnimator<int16_t>* alphaAnimator = viewAnimator_->Alpha(255, 128, ANIMATION_DURATION);
        PropertyAnimator<int16_t>* translationAnimator = viewAnimator_->TranslationX(testImage_->GetX(), testImage_->GetX() + 150, ANIMATION_DURATION);

        alphaAnimator->SetEasingFunction(EasingEquation::LinearEaseNone);
        translationAnimator->SetEasingFunction(EasingEquation::LinearEaseNone);

        parallelGroup_->AddAnimation(alphaAnimator);
        parallelGroup_->AddAnimation(translationAnimator);
        parallelGroup_->Start();

    } else if (&view == sequentialBtn_) {
        // 顺序动画：先执行透明度动画，再执行位移动画
        sequentialGroup_->ClearAnimations();

        PropertyAnimator<int16_t>* alphaAnimator = viewAnimator_->Alpha(255, 100, ANIMATION_DURATION / 2);
        PropertyAnimator<int16_t>* translationAnimator = viewAnimator_->TranslationY(testImage_->GetY(), testImage_->GetY() + 80, ANIMATION_DURATION / 2);

        alphaAnimator->SetEasingFunction(EasingEquation::QuintEaseIn);
        translationAnimator->SetEasingFunction(EasingEquation::QuintEaseOut);

        sequentialGroup_->AddAnimation(alphaAnimator);
        sequentialGroup_->AddAnimation(translationAnimator);
        sequentialGroup_->Start();

    } else if (&view == easingBtn_) {
        // 缓动函数测试：使用弹性缓动
        PropertyAnimator<int16_t>* easingAnimator = viewAnimator_->TranslationX(testImage_->GetX(), testImage_->GetX() + 180, ANIMATION_DURATION);
        easingAnimator->SetPropertyAnimatorCallback(propertyCallback_);
        easingAnimator->SetEasingFunction(EasingEquation::BackEaseInOut);
        easingAnimator->Start();

    } else if (&view == stopBtn_) {
        // 停止所有动画
        viewAnimator_->StopAllAnimations();
        parallelGroup_->Stop();
        sequentialGroup_->Stop();

        // 重置图片位置和透明度
        testImage_->SetPosition(50, 5);
        testImage_->SetOpaScale(255);
        testImage_->Resize(TEST_IMAGE_WIDTH, TEST_IMAGE_HEIGHT);
        testImage_->Invalidate();
    }

    container_->Invalidate();
    return true;
}

} // namespace OHOS