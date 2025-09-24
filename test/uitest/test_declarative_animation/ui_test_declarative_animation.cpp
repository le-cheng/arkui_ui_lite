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

#include "ui_test_declarative_animation.h"
#include "animator/animation_factory.h"
#include "animator/property_animator.h"
#include "common/screen.h"
#include "components/ui_label.h"
#include "components/ui_label_button.h"
#include "components/ui_view.h"
#include "font/ui_font.h"
#include "gfx_utils/color.h"
#include "gfx_utils/style.h"
#include <cstdio>
#include <cstring>
#include <iostream>
#include <windows.h>

namespace OHOS {

// 枚举定义移到匿名命名空间内
enum class DeclarativeAnimationTestType {
    BASIC_ANIMATION = 0,
    PARALLEL_ANIMATION,
    EASING_ANIMATION,
    REPEAT_ANIMATION,
    PRESET_ANIMATION,
    FILE_LOAD_ANIMATION,
    ERROR_HANDLING_TEST
};

constexpr int16_t BUTTON_WIDTH = 120;
constexpr int16_t BUTTON_HEIGHT = 40;
constexpr int16_t DELTA_X_COORDINATE = 150;
constexpr int16_t DELTA_Y_COORDINATE = 75;
constexpr int16_t LABEL_HEIGHT = 29;
constexpr int16_t TITLE_HEIGHT = 20;
constexpr int16_t MAX_LABEL_WIDTH = 500;
constexpr int16_t TEST_VIEW_SIZE = 50;
const uint32_t BUTTON_STYLE_BACKGROUND_COLOR = Color::Blue().full;
const uint32_t BUTTON_STYLE_BORDER_COLOR = Color::White().full;
const uint32_t VIEW_BACKGROUND_COLOR = Color::Red().full;

bool UITestDeclarativeAnimation::OnClick(UIView& view, const ClickEvent& event)
{
    DeclarativeAnimationTestType testType =
        static_cast<DeclarativeAnimationTestType>(reinterpret_cast<uintptr_t>(view.GetViewId()));

    switch (testType) {
        case DeclarativeAnimationTestType::BASIC_ANIMATION:
            return HandleBasicAnimation();
        case DeclarativeAnimationTestType::PARALLEL_ANIMATION:
            return HandleParallelAnimation();
        case DeclarativeAnimationTestType::EASING_ANIMATION:
            return HandleEasingAnimation();
        case DeclarativeAnimationTestType::REPEAT_ANIMATION:
            return HandleRepeatAnimation();
        case DeclarativeAnimationTestType::PRESET_ANIMATION:
            return HandlePresetAnimation();
        case DeclarativeAnimationTestType::FILE_LOAD_ANIMATION:
            return HandleFileLoadAnimation();
        case DeclarativeAnimationTestType::ERROR_HANDLING_TEST:
            return HandleErrorHandlingTest();
        default:
            return false;
    }
}

bool UITestDeclarativeAnimation::HandleParallelAnimation()
{
    if (testView1_ == nullptr || testView2_ == nullptr) {
        return false;
    }

    const char* animationJson = R"({
        "$schema": "animation-schema-v1.0",
        "description": "Parallel animations",
        "animations": [
            {
                "name": "move_x",
                "type": "property",
                "property": "x",
                "duration": 1500,
                "easingtype": "ease_out",
                "from": 50,
                "to": 180
            },
            {
                "name": "move_y",
                "type": "property",
                "property": "y",
                "duration": 1500,
                "easingtype": "ease_in",
                "from": 120,
                "to": 250
            }
        ]
    })";

    AnimationFactory& manager = AnimationFactory::GetInstance();
    if (manager.LoadAnimationsFromString(animationJson)) {
        PropertyAnimator* animator1 = manager.CreateAnimator("move_x", testView1_);
        PropertyAnimator* animator2 = manager.CreateAnimator("move_y", testView2_);

        if (animator1 != nullptr && animator2 != nullptr) {
            animator1->Start();
            animator2->Start();
        }
    }
    return true;
}

bool UITestDeclarativeAnimation::HandleEasingAnimation()
{
    if (testView3_ == nullptr) {
        return false;
    }

    const char* animationJson = R"({
        "$schema": "animation-schema-v1.0",
        "description": "Bounce easing animation",
        "animations": [{
            "name": "bounce_animation",
            "type": "property",
            "property": "x",
            "duration": 2000,
            "easingtype": "ease_out_bounce",
            "from": 50,
            "to": 300
        }]
    })";

    AnimationFactory& manager = AnimationFactory::GetInstance();
    if (manager.LoadAnimationsFromString(animationJson)) {
        PropertyAnimator* animator = manager.CreateAnimator("bounce_animation", testView3_);
        if (animator != nullptr) {
            animator->Start();
        }
    }
    return true;
}

bool UITestDeclarativeAnimation::HandleRepeatAnimation()
{
    if (testView4_ == nullptr) {
        return false;
    }

    const char* animationJson = R"({
        "$schema": "animation-schema-v1.0",
        "description": "Repeat animation",
        "animations": [{
            "name": "repeat_animation",
            "type": "property",
            "property": "y",
            "duration": 800,
            "easingtype": "linear",
            "repeatmode": "reverse",
            "repeatcount": 3,
            "from": 260,
            "to": 350
        }]
    })";

    AnimationFactory& manager = AnimationFactory::GetInstance();
    if (manager.LoadAnimationsFromString(animationJson)) {
        PropertyAnimator* animator = manager.CreateAnimator("repeat_animation", testView1_);
        if (animator != nullptr) {
            animator->Start();
        }
    }
    return true;
}

bool UITestDeclarativeAnimation::HandlePresetAnimation()
{
    const char* jsonConfig = R"({
        "presets": {
            "fade_in": {
                "target": {
                    "property": "opacity",
                    "from": 0,
                    "to": 255
                },
                "timing": {
                    "duration": 1000
                },
                "easing": {
                    "type": "ease_in"
                }
            }
        }
    })";

    AnimationFactory& manager = AnimationFactory::GetInstance();
    if (manager.LoadAnimationsFromString(jsonConfig)) {
        PropertyAnimator* animator = manager.CreateAnimatorFromPreset("fade_in", testView1_);
        if (animator) {
            testView1_->SetStyle(STYLE_BACKGROUND_OPA, 0);
            animator->Start();
            std::cout << "淡入动画已启动" << std::endl;
        }
    } else {
        std::cout << "加载预设动画配置失败" << std::endl;
    }
    return true;
}

bool UITestDeclarativeAnimation::HandleFileLoadAnimation()
{
    AnimationFactory& manager = AnimationFactory::GetInstance();
    const char* configFile = "../doc/animation_config_examples.json";

    if (manager.LoadAnimationsFromFile(configFile)) {
        std::cout << "成功从文件加载动画配置" << std::endl;
        PropertyAnimator* animator = manager.CreateAnimator("slide_in_right", testView2_);
        if (animator && testView2_) {
            manager.StartAnimation("slide_in_right", testView2_);
            std::cout << "从文件加载的动画已启动" << std::endl;
        }
    } else {
        std::cout << "从文件加载动画配置失败" << std::endl;
    }
    return true;
}

bool UITestDeclarativeAnimation::HandleErrorHandlingTest()
{
    const char* invalidJson = R"({
        "animations": [
            {
                "name": "invalid_animation",
                "target": {
                    "property": "invalid_property",
                    "from": "invalid_value",
                    "to": "invalid_value"
                },
                "timing": {
                    "duration": -1000
                }
            }
        ]
    })";

    AnimationFactory& manager = AnimationFactory::GetInstance();
    if (!manager.LoadAnimationsFromString(invalidJson)) {
        std::cout << "正确检测到无效配置" << std::endl;
    } else {
        std::cout << "错误处理测试失败：应该检测到无效配置" << std::endl;
    }

    PropertyAnimator* animator = manager.CreateAnimator("non_existent_animation", testView1_);
    if (animator == nullptr) {
        std::cout << "正确处理了不存在的动画请求" << std::endl;
    } else {
        std::cout << "错误处理测试失败：不应该创建不存在的动画" << std::endl;
    }
    return true;
}

void UITestDeclarativeAnimation::SetUp()
{
    SetConsoleOutputCP(CP_UTF8);
    printf("SetUp\n");
    if (container_ == nullptr) {
        container_ = new UIViewGroup();
        container_->Resize(Screen::GetInstance().GetWidth(), Screen::GetInstance().GetHeight() - BACK_BUTTON_HEIGHT);
        container_->SetStyle(STYLE_BACKGROUND_COLOR, static_cast<int64_t>(Color::White().full));
        CreateTestViews();
    }
}

void UITestDeclarativeAnimation::TearDown()
{
    printf("TearDown\n");
    CleanupTestViews();
    DeleteChildren(container_);
    container_ = nullptr;
}

const UIView* UITestDeclarativeAnimation::GetTestView()
{
    printf("GetTestView\n");
    UIKit_DeclarativeAnimation_Test_Basic_001();
    UIKit_DeclarativeAnimation_Test_Group_002();
    UIKit_DeclarativeAnimation_Test_Easing_003();
    UIKit_DeclarativeAnimation_Test_Repeat_004();
    UIKit_DeclarativeAnimation_Test_Preset_005();
    UIKit_DeclarativeAnimation_Test_FileLoad_006();
    UIKit_DeclarativeAnimation_Test_ErrorHandling_007();
    return container_;
}

#define BLOCK_LEFT 200
#define BTN_LEFT 50

void UITestDeclarativeAnimation::CreateTestViews()
{
    printf("CreateTestViews\n");
    if (container_ == nullptr) {
        return;
    }

    // 创建测试视图1
    testView1_ = new UIView();
    testView1_->SetPosition(BLOCK_LEFT, 50);
    testView1_->Resize(TEST_VIEW_SIZE, TEST_VIEW_SIZE);
    testView1_->SetStyle(STYLE_BACKGROUND_COLOR, static_cast<int64_t>(VIEW_BACKGROUND_COLOR));
    testView1_->SetStyle(STYLE_BORDER_RADIUS, 10);
    container_->Add(testView1_);

    // 创建测试视图2
    testView2_ = new UIView();
    testView2_->SetPosition(BLOCK_LEFT, 120);
    testView2_->Resize(TEST_VIEW_SIZE, TEST_VIEW_SIZE);
    testView2_->SetStyle(STYLE_BACKGROUND_COLOR, static_cast<int64_t>(Color::Green().full));
    testView2_->SetStyle(STYLE_BORDER_RADIUS, 10);
    container_->Add(testView2_);

    // 创建测试视图3
    testView3_ = new UIView();
    testView3_->SetPosition(BLOCK_LEFT, 190);
    testView3_->Resize(TEST_VIEW_SIZE, TEST_VIEW_SIZE);
    testView3_->SetStyle(STYLE_BACKGROUND_COLOR, static_cast<int64_t>(Color::Blue().full));
    testView3_->SetStyle(STYLE_BORDER_RADIUS, 10);
    container_->Add(testView3_);

    // 创建测试视图4
    testView4_ = new UIView();
    testView4_->SetPosition(BLOCK_LEFT, 260);
    testView4_->Resize(TEST_VIEW_SIZE, TEST_VIEW_SIZE);
    testView4_->SetStyle(STYLE_BACKGROUND_COLOR, static_cast<int64_t>(Color::Yellow().full));
    testView4_->SetStyle(STYLE_BORDER_RADIUS, 10);
    container_->Add(testView4_);
}

void UITestDeclarativeAnimation::CleanupTestViews()
{
    printf("CleanupTestViews\n");
    if (container_ != nullptr) {
        if (testView1_) {
            container_->Remove(testView1_);
            delete testView1_;
            testView1_ = nullptr;
        }
        if (testView2_) {
            container_->Remove(testView2_);
            delete testView2_;
            testView2_ = nullptr;
        }
        if (testView3_) {
            container_->Remove(testView3_);
            delete testView3_;
            testView3_ = nullptr;
        }
        if (testView4_) {
            container_->Remove(testView4_);
            delete testView4_;
            testView4_ = nullptr;
        }
    }
}

bool UITestDeclarativeAnimation::HandleBasicAnimation()
{
    printf("%s\n", __func__);
    if (testView1_ == nullptr) {
        return false;
    }

    const char* animationJson = R"({
        "$schema": "animation-schema-v1.0",
        "description": "Basic move animation",
        "animations": [{
            "name": "basic_move",
            "type": "property",
            "property": "x",
            "from": 200,
            "to": 300,
            "duration": 1000,
            "delay": 0,
            "easingtype": "ease_in_out",
            "repeatmode": "restart",
            "repeatcount": 1
        }]
    })";

    AnimationFactory& manager = AnimationFactory::GetInstance();
    if (manager.LoadAnimationsFromString(animationJson)) {
        PropertyAnimator* animator = manager.CreateAnimator("basic_move", testView1_);
        if (animator != nullptr) {
            animator->Start();
        }
    }
    return true;
}

void UITestDeclarativeAnimation::UIKit_DeclarativeAnimation_Test_Basic_001()
{
    printf("UIKit_DeclarativeAnimation_Test_Basic_001\n");

    if (container_ == nullptr || testView1_ == nullptr) {
        return;
    }

    // 创建标题
    UILabel* label = new UILabel();
    label->SetPosition(VIEW_DISTANCE_TO_LEFT_SIDE, VIEW_DISTANCE_TO_TOP_SIDE - 40, MAX_LABEL_WIDTH,
                       TITLE_LABEL_DEFAULT_HEIGHT);
    label->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    label->SetText("基础属性动画测试（扁平化JSON）");
    // 设置label的背景
    label->SetStyle(STYLE_BACKGROUND_COLOR, static_cast<int64_t>(Color::Black().full));
    label->SetStyle(STYLE_BACKGROUND_OPA, OPA_OPAQUE);
    container_->Add(label);

    // 创建测试按钮
    UILabelButton* btn = new UILabelButton();
    btn->SetPosition(BTN_LEFT, 50);
    btn->Resize(BUTTON_WIDTH, BUTTON_HEIGHT);
    btn->SetText("基础动画");
    btn->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    btn->SetStyle(STYLE_BACKGROUND_COLOR, static_cast<int64_t>(BUTTON_STYLE_BACKGROUND_COLOR));
    btn->SetStyle(STYLE_BORDER_RADIUS, 5);
    btn->SetStyle(STYLE_TEXT_COLOR, static_cast<int64_t>(Color::White().full));

    // 设置按钮ID和监听器
    btn->SetViewId(
        reinterpret_cast<const char*>(static_cast<uintptr_t>(DeclarativeAnimationTestType::BASIC_ANIMATION)));
    btn->SetOnClickListener(this);
    container_->Add(btn);
}

void UITestDeclarativeAnimation::UIKit_DeclarativeAnimation_Test_Group_002()
{
    printf("UIKit_DeclarativeAnimation_Test_Group_002\n");

    if (container_ == nullptr || testView1_ == nullptr || testView2_ == nullptr) {
        return;
    }

    // 创建标题
    UILabel* label = new UILabel();
    label->SetPosition(VIEW_DISTANCE_TO_LEFT_SIDE, 200);
    label->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    label->SetText("并行动画测试");
    container_->Add(label);

    // 创建测试按钮
    UILabelButton* btn = new UILabelButton();
    btn->SetPosition(BTN_LEFT, 120);
    btn->Resize(BUTTON_WIDTH, BUTTON_HEIGHT);
    btn->SetText("并行动画");
    btn->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    btn->SetStyle(STYLE_BACKGROUND_COLOR, static_cast<int64_t>(Color::Green().full));
    btn->SetStyle(STYLE_BORDER_RADIUS, 5);
    btn->SetStyle(STYLE_TEXT_COLOR, static_cast<int64_t>(Color::White().full));

    // 设置按钮ID和监听器
    btn->SetViewId(
        reinterpret_cast<const char*>(static_cast<uintptr_t>(DeclarativeAnimationTestType::PARALLEL_ANIMATION)));
    btn->SetOnClickListener(this);
    container_->Add(btn);
}

void UITestDeclarativeAnimation::UIKit_DeclarativeAnimation_Test_Easing_003()
{
    printf("UIKit_DeclarativeAnimation_Test_Easing_003\n");

    if (container_ == nullptr || testView3_ == nullptr) {
        return;
    }

    // 创建标题
    UILabel* label = new UILabel();
    label->SetPosition(VIEW_DISTANCE_TO_LEFT_SIDE, 300);
    label->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    label->SetText("缓动函数测试");
    container_->Add(label);

    // 创建测试按钮
    UILabelButton* btn = new UILabelButton();
    btn->SetPosition(BTN_LEFT, 190);
    btn->Resize(BUTTON_WIDTH, BUTTON_HEIGHT);
    btn->SetText("缓动函数");
    btn->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    btn->SetStyle(STYLE_BACKGROUND_COLOR, static_cast<int64_t>(Color::Blue().full));
    btn->SetStyle(STYLE_BORDER_RADIUS, 5);
    btn->SetStyle(STYLE_TEXT_COLOR, static_cast<int64_t>(Color::White().full));

    // 设置按钮ID和监听器
    btn->SetViewId(
        reinterpret_cast<const char*>(static_cast<uintptr_t>(DeclarativeAnimationTestType::EASING_ANIMATION)));
    btn->SetOnClickListener(this);
    container_->Add(btn);
}

void UITestDeclarativeAnimation::UIKit_DeclarativeAnimation_Test_Repeat_004()
{
    printf("UIKit_DeclarativeAnimation_Test_Repeat_004\n");

    if (container_ == nullptr || testView4_ == nullptr) {
        return;
    }

    // 创建标题
    UILabel* label = new UILabel();
    label->SetPosition(VIEW_DISTANCE_TO_LEFT_SIDE, 400);
    label->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    label->SetText("重复动画测试");
    container_->Add(label);

    // 创建测试按钮
    UILabelButton* btn = new UILabelButton();
    btn->SetPosition(BTN_LEFT, 260);
    btn->Resize(BUTTON_WIDTH, BUTTON_HEIGHT);
    btn->SetText("重复动画");
    btn->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    btn->SetStyle(STYLE_BACKGROUND_COLOR, static_cast<int64_t>(Color::Yellow().full));
    btn->SetStyle(STYLE_BORDER_RADIUS, 5);
    btn->SetStyle(STYLE_TEXT_COLOR, static_cast<int64_t>(Color::Black().full));

    // 设置按钮ID和监听器
    btn->SetViewId(
        reinterpret_cast<const char*>(static_cast<uintptr_t>(DeclarativeAnimationTestType::REPEAT_ANIMATION)));
    btn->SetOnClickListener(this);
    container_->Add(btn);
}

void UITestDeclarativeAnimation::UIKit_DeclarativeAnimation_Test_Preset_005()
{
    if (container_ == nullptr) {
        return;
    }

    UILabel* label = new UILabel();
    label->SetPosition(TEXT_DISTANCE_TO_LEFT_SIDE, 400);
    label->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    label->SetText("预设动画测试");
    container_->Add(label);

    UILabelButton* btn = new UILabelButton();
    btn->SetPosition(50, 430);
    btn->Resize(BUTTON_WIDTH, BUTTON_HEIGHT);
    btn->SetText("淡入动画");
    btn->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    btn->SetStyle(STYLE_BACKGROUND_COLOR, static_cast<int64_t>(Color::Orange().full));
    btn->SetStyle(STYLE_BORDER_RADIUS, 5);
    btn->SetStyle(STYLE_TEXT_COLOR, static_cast<int64_t>(Color::White().full));

    // 设置按钮ID和监听器
    btn->SetViewId(
        reinterpret_cast<const char*>(static_cast<uintptr_t>(DeclarativeAnimationTestType::PRESET_ANIMATION)));
    btn->SetOnClickListener(this);

    container_->Add(btn);
}

void UITestDeclarativeAnimation::UIKit_DeclarativeAnimation_Test_FileLoad_006()
{
    if (container_ == nullptr) {
        return;
    }

    UILabel* label = new UILabel();
    label->SetPosition(200, 400);
    label->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    label->SetText("文件加载测试");
    container_->Add(label);

    UILabelButton* btn = new UILabelButton();
    btn->SetPosition(BTN_LEFT, 430);
    btn->Resize(BUTTON_WIDTH, BUTTON_HEIGHT);
    btn->SetText("加载文件");
    btn->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    btn->SetStyle(STYLE_BACKGROUND_COLOR, static_cast<int64_t>(Color::Purple().full));
    btn->SetStyle(STYLE_BORDER_RADIUS, 5);
    btn->SetStyle(STYLE_TEXT_COLOR, static_cast<int64_t>(Color::White().full));

    // 设置按钮ID和监听器
    btn->SetViewId(
        reinterpret_cast<const char*>(static_cast<uintptr_t>(DeclarativeAnimationTestType::FILE_LOAD_ANIMATION)));
    btn->SetOnClickListener(this);

    container_->Add(btn);
}

void UITestDeclarativeAnimation::UIKit_DeclarativeAnimation_Test_ErrorHandling_007()
{
    if (container_ == nullptr) {
        return;
    }

    UILabel* label = new UILabel();
    label->SetPosition(350, 400);
    label->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    label->SetText("错误处理测试");
    container_->Add(label);

    UILabelButton* btn = new UILabelButton();
    btn->SetPosition(350, 430);
    btn->Resize(BUTTON_WIDTH, BUTTON_HEIGHT);
    btn->SetText("错误测试");
    btn->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    btn->SetStyle(STYLE_BACKGROUND_COLOR, static_cast<int64_t>(Color::Gray().full));
    btn->SetStyle(STYLE_BORDER_RADIUS, 5);
    btn->SetStyle(STYLE_TEXT_COLOR, static_cast<int64_t>(Color::White().full));

    // 设置按钮ID和监听器
    btn->SetViewId(
        reinterpret_cast<const char*>(static_cast<uintptr_t>(DeclarativeAnimationTestType::ERROR_HANDLING_TEST)));
    btn->SetOnClickListener(this);

    container_->Add(btn);
}

void UITestDeclarativeAnimation::CreateTestButton(const char* text,
                                                  int16_t x,
                                                  int16_t y,
                                                  UIView::OnClickListener* listener)
{
    if (container_ == nullptr || text == nullptr || listener == nullptr) {
        return;
    }

    UILabelButton* button = new UILabelButton();
    button->SetPosition(x, y);
    button->Resize(BUTTON_WIDTH, BUTTON_HEIGHT);
    button->SetText(text);
    button->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    button->SetStyle(STYLE_BACKGROUND_COLOR, Color::ColorTo32(Color::Gray()));
    button->SetStyle(STYLE_BACKGROUND_OPA, OPA_OPAQUE);
    button->SetStyle(STYLE_BORDER_RADIUS, BUTTON_HEIGHT >> 1);
    button->SetStyle(STYLE_TEXT_COLOR, Color::White().full);
    button->SetOnClickListener(listener);

    container_->Add(button);
}

void UITestDeclarativeAnimation::InnerTestTitle(const char* title, int16_t y)
{
    if (container_ == nullptr || title == nullptr) {
        return;
    }

    UILabel* titleLabel = new UILabel();
    titleLabel->SetPosition(VIEW_DISTANCE_TO_LEFT_SIDE, y);
    titleLabel->Resize(MAX_LABEL_WIDTH, TITLE_HEIGHT);
    titleLabel->SetText(title);
    titleLabel->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    titleLabel->SetStyle(STYLE_TEXT_COLOR, Color::Black().full);

    container_->Add(titleLabel);
}

} // namespace OHOS