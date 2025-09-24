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

#include "ui_test_animator_event_callback.h"

#include "animator/property_animator.h"
#include "animator/view_property_animator.h"
#include "animator/animation_group.h"
#include "common/screen.h"
#include "components/ui_label.h"
#include "components/ui_label_button.h"
#include "font/ui_font.h"
#include "test_resource_config.h"
#include <iostream>
#include <windows.h>

#define BUTTON_WIDTH 200
#define BUTTON_HEIGHT 50
#define BUTTON_MARGIN 10
#define LABEL_HEIGHT 30

namespace OHOS {

/**
 * @brief 测试用的属性动画回调类
 *
 * 继承自PropertyAnimatorCallback，用于测试属性动画的回调情况
 */
class TestAnimatorEventCallback : public PropertyAnimatorCallback {
public:
    TestAnimatorEventCallback() : startCount_(0), updateCount_(0), endCount_(0)
    {
        SetConsoleOutputCP(CP_UTF8);
    }

    void OnStart(UIView* view) override
    {
        startCount_++;
        std::cout << "[属性动画回调] 动画开始" << std::endl;
    }

    void OnUpdate(UIView* view, float progress) override
    {
        updateCount_++;
        if (updateCount_ % 10 == 0) { // 每10次更新打印一次，避免输出过多
            std::cout << "[属性动画回调] 动画更新 - 进度: " << progress << std::endl;
        }
    }

    void OnEnd(UIView* view) override
    {
        endCount_++;
        std::cout << "[属性动画回调] 动画结束" << std::endl;
    }

    // 获取统计信息
    uint32_t GetStartCount() const { return startCount_; }
    uint32_t GetUpdateCount() const { return updateCount_; }
    uint32_t GetEndCount() const { return endCount_; }

    void PrintStatistics() const
    {
        std::cout << "\n=== 属性动画回调统计 ===" << std::endl;
        std::cout << "开始事件: " << startCount_ << " 次" << std::endl;
        std::cout << "更新事件: " << updateCount_ << " 次" << std::endl;
        std::cout << "结束事件: " << endCount_ << " 次" << std::endl;
        std::cout << "==================\n" << std::endl;
    }

private:
    uint32_t startCount_;
    uint32_t updateCount_;
    uint32_t endCount_;
};

void UITestAnimatorEventCallback::SetUp()
{
    if (container_ == nullptr) {
        container_ = new UIScrollView();
        container_->Resize(Screen::GetInstance().GetWidth(), Screen::GetInstance().GetHeight() - BACK_BUTTON_HEIGHT);
        container_->SetThrowDrag(true);
        container_->SetHorizontalScrollState(false);
        container_->SetVerticalScrollState(true);
    }
}

void UITestAnimatorEventCallback::TearDown()
{
    DeleteChildren(container_);
    container_ = nullptr;
}

const UIView* UITestAnimatorEventCallback::GetTestView()
{
    if (container_ == nullptr) {
        return nullptr;
    }

    SetConsoleOutputCP(CP_UTF8);

    // 创建标题标签
    UILabel* titleLabel = new UILabel();
    titleLabel->SetPosition(50, 20);
    titleLabel->SetWidth(300);
    titleLabel->SetHeight(LABEL_HEIGHT);
    titleLabel->SetText("动画事件回调测试");
    titleLabel->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    container_->Add(titleLabel);

    // 创建测试用的标签
    testLabel_ = new UILabel();
    testLabel_->SetPosition(50, 60);
    testLabel_->SetWidth(200);
    testLabel_->SetHeight(50);
    testLabel_->SetText("测试目标");
    testLabel_->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    testLabel_->SetStyle(STYLE_BACKGROUND_COLOR, Color::Blue().full);
    testLabel_->SetStyle(STYLE_TEXT_COLOR, Color::White().full);
    container_->Add(testLabel_);

    int16_t yPos = 130;

    // 创建基础事件回调测试按钮
    basicTestBtn_ = new UILabelButton();
    SetUpButton(basicTestBtn_, "基础事件回调测试", 50, yPos);
    container_->Add(basicTestBtn_);
    yPos += BUTTON_HEIGHT + BUTTON_MARGIN;

    // 创建暂停恢复测试按钮
    pauseResumeBtn_ = new UILabelButton();
    SetUpButton(pauseResumeBtn_, "暂停恢复事件测试", 50, yPos);
    container_->Add(pauseResumeBtn_);
    yPos += BUTTON_HEIGHT + BUTTON_MARGIN;

    // 创建重复动画测试按钮
    repeatTestBtn_ = new UILabelButton();
    SetUpButton(repeatTestBtn_, "重复动画事件测试", 50, yPos);
    container_->Add(repeatTestBtn_);
    yPos += BUTTON_HEIGHT + BUTTON_MARGIN;

    // 创建ViewPropertyAnimator测试按钮
    viewAnimatorBtn_ = new UILabelButton();
    SetUpButton(viewAnimatorBtn_, "ViewAnimator事件测试", 50, yPos);
    container_->Add(viewAnimatorBtn_);
    yPos += BUTTON_HEIGHT + BUTTON_MARGIN;

    // 创建多回调对象测试按钮
    multiCallbackBtn_ = new UILabelButton();
    SetUpButton(multiCallbackBtn_, "多回调对象测试", 50, yPos);
    container_->Add(multiCallbackBtn_);

    std::cout << "动画事件回调测试界面已创建，请点击按钮进行测试" << std::endl;

    return container_;
}

void UITestAnimatorEventCallback::UIKit_Animator_Event_Callback_Test_001()
{
    if (container_ == nullptr) {
        return;
    }

    SetConsoleOutputCP(CP_UTF8);
    std::cout << "\n=== 开始动画事件回调系统测试 ===\n" << std::endl;

    // 创建测试标签
    UILabel* testLabel = new UILabel();
    testLabel->SetPosition(50, 50);
    testLabel->SetWidth(200);
    testLabel->SetHeight(50);
    testLabel->SetText("事件回调测试");
    testLabel->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    container_->Add(testLabel);

    // 创建事件回调对象
    TestAnimatorEventCallback* eventCallback = new TestAnimatorEventCallback();

    // 测试1: 基础PropertyAnimator事件回调
    std::cout << "\n--- 测试1: PropertyAnimator基础事件回调 ---" << std::endl;
    {
        ViewPropertySetter* setter = new ViewPropertySetter(PROPERTY_X);
        IntEvaluator* evaluator = new IntEvaluator();
        PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>(
            testLabel, setter, evaluator, 50, 250, 2000, false);

        // 添加事件回调
        animator->AddEventCallback(eventCallback);

        std::cout << "启动X轴移动动画 (50 -> 250, 2秒)" << std::endl;
        animator->Start();

        // 等待动画完成
        Sleep(2500);

        delete animator;
        delete setter;
        delete evaluator;
    }

    // 测试2: 暂停和恢复事件
    std::cout << "\n--- 测试2: 暂停和恢复事件回调 ---" << std::endl;
    {
        ViewPropertySetter* setter = new ViewPropertySetter(PROPERTY_Y);
        IntEvaluator* evaluator = new IntEvaluator();
        PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>(
            testLabel, setter, evaluator, 50, 200, 3000, false);

        animator->AddEventCallback(eventCallback);

        std::cout << "启动Y轴移动动画 (50 -> 200, 3秒)" << std::endl;
        animator->Start();

        // 1秒后暂停
        Sleep(1000);
        std::cout << "暂停动画" << std::endl;
        animator->Pause();

        // 1秒后恢复
        Sleep(1000);
        std::cout << "恢复动画" << std::endl;
        animator->Resume();

        // 等待动画完成
        Sleep(2500);

        delete animator;
        delete setter;
        delete evaluator;
    }

    // 测试3: 重复动画事件
    std::cout << "\n--- 测试3: 重复动画事件回调 ---" << std::endl;
    {
        ViewPropertySetter* setter = new ViewPropertySetter(PROPERTY_OPACITY);
        IntEvaluator* evaluator = new IntEvaluator();
        PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>(
            testLabel, setter, evaluator, 255, 100, 1000, true); // 重复动画

        animator->AddEventCallback(eventCallback);

        std::cout << "启动透明度重复动画 (255 -> 100, 1秒, 重复)" << std::endl;
        animator->Start();

        // 运行3秒，观察重复事件
        Sleep(3500);

        std::cout << "停止重复动画" << std::endl;
        animator->Stop();

        delete animator;
        delete setter;
        delete evaluator;
    }

    // 测试4: ViewPropertyAnimator事件回调
    std::cout << "\n--- 测试4: ViewPropertyAnimator事件回调 ---" << std::endl;
    {
        ViewPropertyAnimator* viewAnimator = ViewPropertyAnimator::Animate(testLabel);
        PropertyAnimator<int16_t>* alphaAnimator = viewAnimator->Alpha(100, 255, 1500);

        // 添加事件回调
        alphaAnimator->AddEventCallback(eventCallback);

        std::cout << "启动ViewPropertyAnimator透明度动画 (100 -> 255, 1.5秒)" << std::endl;
        alphaAnimator->Start();

        // 等待动画完成
        Sleep(2000);

        delete viewAnimator;
    }

    // 测试5: 多个回调对象
    std::cout << "\n--- 测试5: 多个事件回调对象 ---" << std::endl;
    {
        TestAnimatorEventCallback* callback2 = new TestAnimatorEventCallback();

        ViewPropertySetter* setter = new ViewPropertySetter(PROPERTY_WIDTH);
        IntEvaluator* evaluator = new IntEvaluator();
        PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>(
            testLabel, setter, evaluator, 200, 300, 1500, false);

        // 添加多个事件回调
        animator->AddEventCallback(eventCallback);
        animator->AddEventCallback(callback2);

        std::cout << "启动宽度动画，使用两个回调对象 (200 -> 300, 1.5秒)" << std::endl;
        animator->Start();

        // 等待动画完成
        Sleep(2000);

        // 移除一个回调
        animator->RemoveEventCallback(callback2);

        delete animator;
        delete setter;
        delete evaluator;
        delete callback2;
    }

    // 打印统计信息
    eventCallback->PrintStatistics();

    // 清理
    delete eventCallback;

    std::cout << "=== 动画事件回调系统测试完成 ===\n" << std::endl;
}

void UITestAnimatorEventCallback::SetUpButton(UILabelButton* btn, const char* title, int16_t x, int16_t y)
{
    if (btn == nullptr) {
        return;
    }

    btn->SetPosition(x, y);
    btn->SetWidth(BUTTON_WIDTH);
    btn->SetHeight(BUTTON_HEIGHT);
    btn->SetText(title);
    btn->SetFont(DEFAULT_VECTOR_FONT_FILENAME, FONT_DEFAULT_SIZE);
    btn->SetStyle(STYLE_BORDER_RADIUS, 10);
    btn->SetStyle(STYLE_BACKGROUND_COLOR, Color::Gray().full);
    btn->SetStyle(STYLE_TEXT_COLOR, Color::White().full);
    btn->SetOnClickListener(this);
    btn->SetTouchable(true);
    btn->SetVisible(true);
}

bool UITestAnimatorEventCallback::OnClick(UIView& view, const ClickEvent& event)
{
    std::cout << "按钮被点击" << std::endl;

    if (&view == basicTestBtn_) {
        std::cout << "执行基础事件回调测试" << std::endl;
        TestBasicEventCallback();
    } else if (&view == pauseResumeBtn_) {
        std::cout << "执行暂停恢复事件测试" << std::endl;
        TestPauseResumeEvent();
    } else if (&view == repeatTestBtn_) {
        std::cout << "执行重复动画事件测试" << std::endl;
        TestRepeatEvent();
    } else if (&view == viewAnimatorBtn_) {
        std::cout << "执行ViewPropertyAnimator事件测试" << std::endl;
        TestViewPropertyAnimatorEvent();
    } else if (&view == multiCallbackBtn_) {
        std::cout << "执行多回调对象测试" << std::endl;
        TestMultipleCallbacks();
    }

    return true;
}

void UITestAnimatorEventCallback::TestBasicEventCallback()
{
    std::cout << "\n=== 基础事件回调测试开始 ===" << std::endl;

    // 创建测试回调对象
    TestAnimatorEventCallback* callback = new TestAnimatorEventCallback();

    // 创建ViewPropertyAnimator进行基础事件回调测试
    ViewPropertyAnimator* viewAnimator = new ViewPropertyAnimator(testLabel_);

    // 获取当前位置并创建X轴位移动画
    int16_t currentX = testLabel_->GetX();
    PropertyAnimator<int16_t>* animator = viewAnimator->TranslationX(currentX, currentX + 100, 2000);

    // 设置属性动画回调
    animator->SetPropertyAnimatorCallback(callback);

    // 启动动画
    animator->Start();

    std::cout << "基础事件回调测试已启动，动画时长2秒" << std::endl;
}

void UITestAnimatorEventCallback::TestPauseResumeEvent()
{
    std::cout << "\n=== 暂停恢复事件测试开始 ===" << std::endl;

    // 创建测试回调对象
    TestAnimatorEventCallback* callback = new TestAnimatorEventCallback();

    // 创建ViewPropertyAnimator进行暂停恢复测试
    ViewPropertyAnimator* viewAnimator = new ViewPropertyAnimator(testLabel_);

    // 获取当前位置并创建Y轴位移动画
    int16_t currentY = testLabel_->GetY();
    PropertyAnimator<int16_t>* animator = viewAnimator->TranslationY(currentY, currentY + 200, 4000);

    // 设置属性动画回调
    animator->SetPropertyAnimatorCallback(callback);

    // 启动动画
    animator->Start();

    std::cout << "动画已启动，将在1秒后暂停，再1秒后恢复" << std::endl;
}

void UITestAnimatorEventCallback::TestRepeatEvent()
{
    std::cout << "\n=== 重复动画事件测试开始 ===" << std::endl;

    // 创建测试回调对象
    TestAnimatorEventCallback* callback = new TestAnimatorEventCallback();

    // 创建ViewPropertyAnimator进行重复动画测试
    ViewPropertyAnimator* viewAnimator = new ViewPropertyAnimator(testLabel_);

    // 获取当前宽度并创建宽度动画
    int16_t currentWidth = testLabel_->GetWidth();
    PropertyAnimator<int16_t>* animator = viewAnimator->Width(currentWidth, currentWidth + 100, 1000);

    // 设置属性动画回调
    animator->SetPropertyAnimatorCallback(callback);

    // 启动动画
    animator->Start();

    std::cout << "重复动画测试已启动" << std::endl;
}

void UITestAnimatorEventCallback::TestViewPropertyAnimatorEvent()
{
    std::cout << "\n=== ViewPropertyAnimator事件测试开始 ===" << std::endl;

    // 创建测试回调对象
    TestAnimatorEventCallback* callback = new TestAnimatorEventCallback();

    // 创建ViewPropertyAnimator进行事件回调测试
    ViewPropertyAnimator* viewAnimator = new ViewPropertyAnimator(testLabel_);

    // 创建透明度动画
    PropertyAnimator<int16_t>* animator = viewAnimator->Alpha(255, 76, 2000); // 从不透明到30%透明度

    // 设置属性动画回调
    animator->SetPropertyAnimatorCallback(callback);

    // 启动动画
    animator->Start();

    std::cout << "ViewPropertyAnimator事件测试已启动" << std::endl;
}

void UITestAnimatorEventCallback::TestMultipleCallbacks()
{
    std::cout << "\n=== 属性动画回调测试开始 ===" << std::endl;

    // 创建测试回调对象
    TestAnimatorEventCallback* callback = new TestAnimatorEventCallback();

    // 创建ViewPropertyAnimator
    ViewPropertyAnimator* viewAnimator = new ViewPropertyAnimator(testLabel_);

    // 创建透明度动画
    PropertyAnimator<int16_t>* animator = viewAnimator->Alpha(255, 128, 3000); // 从不透明到半透明

    // 设置属性动画回调
    animator->SetPropertyAnimatorCallback(callback);

    // 启动动画
    animator->Start();

    std::cout << "属性动画回调测试已启动" << std::endl;
}

} // namespace OHOS