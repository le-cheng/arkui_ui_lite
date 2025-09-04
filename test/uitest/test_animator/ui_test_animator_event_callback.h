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

#ifndef UI_TEST_ANIMATOR_EVENT_CALLBACK_H
#define UI_TEST_ANIMATOR_EVENT_CALLBACK_H

#include "components/ui_scroll_view.h"
#include "components/ui_label_button.h"
#include "ui_test.h"

namespace OHOS {
/**
 * @brief 动画事件回调系统测试类
 *
 * 测试动画框架的完整事件回调机制，包括：
 * - 开始、更新、结束、暂停、恢复、销毁、重复事件
 * - 多个回调对象管理
 * - 事件参数传递
 * - 错误处理机制
 *
 * @since 1.0
 * @version 1.0
 */
class UITestAnimatorEventCallback : public UITest, public UIView::OnClickListener {
public:
    /**
     * @brief 构造函数
     */
    UITestAnimatorEventCallback() {}
    
    /**
     * @brief 析构函数
     */
    ~UITestAnimatorEventCallback() {}
    
    /**
     * @brief 设置测试环境
     */
    void SetUp() override;
    
    /**
     * @brief 清理测试环境
     */
    void TearDown() override;
    
    /**
     * @brief 获取测试视图
     *
     * @return 测试视图指针
     */
    const UIView* GetTestView() override;
    
    /**
     * @brief 按钮点击事件处理
     *
     * @param view 被点击的视图
     * @param event 点击事件
     * @return 是否处理了事件
     */
    bool OnClick(UIView& view, const ClickEvent& event) override;
    
    /**
     * @brief 设置按钮
     *
     * @param btn 按钮指针
     * @param title 按钮标题
     * @param x X坐标
     * @param y Y坐标
     */
    void SetUpButton(UILabelButton* btn, const char* title, int16_t x, int16_t y);
    
    /**
     * @brief 动画事件回调系统综合测试
     *
     * 测试内容：
     * 1. PropertyAnimator基础事件回调
     * 2. 暂停和恢复事件回调
     * 3. 重复动画事件回调
     * 4. ViewPropertyAnimator事件回调
     * 5. 多个回调对象管理
     * 6. 事件统计和验证
     */
    void UIKit_Animator_Event_Callback_Test_001();
    
    /**
     * @brief 基础事件回调测试
     */
    void TestBasicEventCallback();
    
    /**
     * @brief 暂停恢复事件测试
     */
    void TestPauseResumeEvent();
    
    /**
     * @brief 重复动画事件测试
     */
    void TestRepeatEvent();
    
    /**
     * @brief ViewPropertyAnimator事件测试
     */
    void TestViewPropertyAnimatorEvent();
    
    /**
     * @brief 多回调对象测试
     */
    void TestMultipleCallbacks();
    
private:
    UIScrollView* container_ = nullptr;
    UILabelButton* basicTestBtn_ = nullptr;
    UILabelButton* pauseResumeBtn_ = nullptr;
    UILabelButton* repeatTestBtn_ = nullptr;
    UILabelButton* viewAnimatorBtn_ = nullptr;
    UILabelButton* multiCallbackBtn_ = nullptr;
    UILabel* testLabel_ = nullptr;
};

} // namespace OHOS

#endif // UI_TEST_ANIMATOR_EVENT_CALLBACK_H