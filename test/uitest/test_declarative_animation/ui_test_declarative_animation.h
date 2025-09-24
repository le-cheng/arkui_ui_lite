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

#ifndef UI_TEST_DECLARATIVE_ANIMATION_H
#define UI_TEST_DECLARATIVE_ANIMATION_H

#include "components/ui_view_group.h"
#include "components/ui_label.h"
#include "components/ui_label_button.h"
#include "ui_test.h"

namespace OHOS {

/**
 * @brief 声明式动画测试类
 * 测试基于JSON配置的声明式动画系统功能
 */
class UITestDeclarativeAnimation : public UITest, public UIView::OnClickListener {
public:
    UITestDeclarativeAnimation() {}
    ~UITestDeclarativeAnimation() {}
    void SetUp() override;
    void TearDown() override;
    const UIView* GetTestView() override;
    
    // 实现OnClickListener接口
    bool OnClick(UIView& view, const ClickEvent& event) override;

    /**
     * @brief 测试基本属性动画配置（扁平化JSON格式）
     */
    void UIKit_DeclarativeAnimation_Test_Basic_001();

    /**
     * @brief 测试多属性并行动画
     */
    void UIKit_DeclarativeAnimation_Test_Group_002();

    /**
     * @brief 测试缓动函数配置
     */
    void UIKit_DeclarativeAnimation_Test_Easing_003();

    /**
     * @brief 测试重复模式配置
     */
    void UIKit_DeclarativeAnimation_Test_Repeat_004();

    /**
     * @brief 测试预设动画配置
     */
    void UIKit_DeclarativeAnimation_Test_Preset_005();

    /**
     * @brief 测试JSON文件加载
     */
    void UIKit_DeclarativeAnimation_Test_FileLoad_006();

    /**
     * @brief 测试错误处理和边界情况
     */
    void UIKit_DeclarativeAnimation_Test_ErrorHandling_007();

    /**
     * @brief 测试动画生命周期管理
     */
    void UIKit_DeclarativeAnimation_Test_Lifecycle_008();

private:
    UIViewGroup* container_ = nullptr;
    UIView* testView1_ = nullptr;
    UIView* testView2_ = nullptr;
    UIView* testView3_ = nullptr;
    UIView* testView4_ = nullptr;

    void CreateTestViews();
    void CleanupTestViews();
    void CreateTestButton(const char* text, int16_t x, int16_t y, UIView::OnClickListener* listener);
    void InnerTestTitle(const char* title, int16_t y);
    
    // 动画处理方法
    bool HandleBasicAnimation();
    bool HandleParallelAnimation();
    bool HandleEasingAnimation();
    bool HandleRepeatAnimation();
    bool HandlePresetAnimation();
    bool HandleFileLoadAnimation();
    bool HandleErrorHandlingTest();
};

} // namespace OHOS
#endif // UI_TEST_DECLARATIVE_ANIMATION_H