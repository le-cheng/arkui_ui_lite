/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#ifndef UI_LITE_ANIMATION_FACTORY_H
#define UI_LITE_ANIMATION_FACTORY_H

#include "animator/animation_config.h"
#include "animator/animation_json_parser.h"
#include "animator/property_animator.h"
#include "animator/interpolation.h"
#include "animator/animation_group.h"
#include "components/ui_view.h"
#include "gfx_utils/list.h"
#include <memory>
#include <cstring>

namespace OHOS {

/**
 * @brief 运行中动画器键值对
 */
struct RunningAnimatorPair {
    UIView* view;                       // 目标视图指针
    List<PropertyAnimator*> animators;  // 该视图的动画器列表

    RunningAnimatorPair() : view(nullptr) {}

    // 拷贝构造函数
    RunningAnimatorPair(const RunningAnimatorPair& other) : view(other.view), animators(other.animators) {}

    // 赋值操作符
    RunningAnimatorPair& operator=(const RunningAnimatorPair& other) {
        if (this != &other) {
            view = other.view;
            animators = other.animators;
        }
        return *this;
    }
};

/**
 * @brief 动画工厂类
 * 负责根据配置创建PropertyAnimator实例，同时提供声明式动画管理功能
 */
class AnimationFactory {
public:
    static AnimationFactory& GetInstance();

    /**
     * @brief 从JSON文件加载动画配置
     * @param filePath JSON文件路径
     * @return 加载是否成功
     */
    bool LoadAnimationsFromFile(const char* filePath);

    /**
     * @brief 从JSON字符串加载动画配置
     * @param jsonString JSON字符串
     * @return 加载是否成功
     */
    bool LoadAnimationsFromString(const char* jsonString);

    /**
     * @brief 根据动画ID创建动画器
     * @param animationId 动画ID
     * @param targetView 目标视图
     * @return 动画器指针，失败返回nullptr
     */
    PropertyAnimator* CreateAnimator(const char* animationId, UIView* targetView);

    /**
     * @brief 根据动画配置创建PropertyAnimator
     * @param config 动画配置
     * @param targetView 目标视图
     * @return PropertyAnimator指针，失败返回nullptr
     */
    PropertyAnimator* CreateAnimator(const AnimationConfig& config, UIView* targetView);

    /**
     * @brief 根据预设名称创建动画器
     * @param presetName 预设名称
     * @param targetView 目标视图
     * @return 动画器指针，失败返回nullptr
     */
    PropertyAnimator* CreateAnimatorFromPreset(const char* presetName, UIView* targetView);

    /**
     * @brief 根据预设配置创建PropertyAnimator
     * @param preset 预设配置
     * @param targetView 目标视图
     * @return PropertyAnimator指针，失败返回nullptr
     */
    PropertyAnimator* CreateAnimatorFromPreset(const AnimationPreset& preset, UIView* targetView);

    /**
     * @brief 创建动画集合
     * @param setId 动画集合ID
     * @param targetView 目标视图
     * @return 动画组指针，失败返回nullptr
     */
    AnimationGroup* CreateAnimationSet(const char* setId, UIView* targetView);

    /**
     * @brief 创建动画组（顺序执行）
     * @param animationSet 动画集合配置
     * @param targetView 目标视图
     * @param animationList 动画配置列表
     * @return 动画组指针，失败返回nullptr
     */
    AnimationGroup* CreateSequentialAnimationGroup(const AnimationSet& animationSet,
                                                   UIView* targetView,
                                                   List<AnimationConfig>* animationList);

    /**
     * @brief 创建动画组（并行执行）
     * @param animationSet 动画集合配置
     * @param targetView 目标视图
     * @param animationList 动画配置列表
     * @return 动画组指针，失败返回nullptr
     */
    AnimationGroup* CreateParallelAnimationGroup(const AnimationSet& animationSet,
                                                  UIView* targetView,
                                                  List<AnimationConfig>* animationList);

    /**
     * @brief 设置动画属性值
     * @param animator 动画器
     * @param property 属性类型
     * @param startValue 起始值
     * @param endValue 结束值
     * @return 设置是否成功
     */
    bool SetAnimationProperty(PropertyAnimator* animator,
                             AnimationProperty property,
                             float startValue,
                             float endValue);

    /**
     * @brief 启动动画
     * @param animationId 动画ID
     * @param targetView 目标视图
     * @return 启动是否成功
     */
    bool StartAnimation(const char* animationId, UIView* targetView);

    /**
     * @brief 启动预设动画
     * @param presetName 预设名称
     * @param targetView 目标视图
     * @return 启动是否成功
     */
    bool StartPresetAnimation(const char* presetName, UIView* targetView);

    /**
     * @brief 启动动画集合
     * @param setId 动画集合ID
     * @param targetView 目标视图
     * @return 启动是否成功
     */
    bool StartAnimationSet(const char* setId, UIView* targetView);

    /**
     * @brief 停止指定视图的所有动画
     * @param targetView 目标视图
     */
    void StopAllAnimations(UIView* targetView);

    /**
     * @brief 暂停指定视图的所有动画
     * @param targetView 目标视图
     */
    void PauseAllAnimations(UIView* targetView);

    /**
     * @brief 恢复指定视图的所有动画
     * @param targetView 目标视图
     */
    void ResumeAllAnimations(UIView* targetView);

    /**
     * @brief 获取已加载的动画配置列表
     * @return 动画ID列表
     */
    List<const char*> GetLoadedAnimations() const;

    /**
     * @brief 获取已加载的预设动画列表
     * @return 预设名称列表
     */
    List<const char*> GetLoadedPresets() const;

    /**
     * @brief 获取已加载的动画集合列表
     * @return 动画集合ID列表
     */
    List<const char*> GetLoadedAnimationSets() const;

    /**
     * @brief 清除所有配置
     */
    void ClearAllConfigurations();

private:
    /**
     * @brief 私有构造函数（单例模式）
     */
    AnimationFactory() : debugMode_(false) {}

    /**
     * @brief 析构函数
     */
    ~AnimationFactory();

    /**
     * @brief 禁用拷贝构造函数
     */
    AnimationFactory(const AnimationFactory&) = delete;

    /**
     * @brief 禁用赋值操作符
     */
    AnimationFactory& operator=(const AnimationFactory&) = delete;

    /**
     * @brief 处理动画文档
     * @param document 动画文档
     * @return 处理是否成功
     */
    bool ProcessAnimationDocument(const AnimationDocument& document);

    // SetError方法已移除，错误信息直接打印到控制台

    /**
     * @brief 验证动画配置
     * @param config 动画配置
     * @return 验证是否通过
     */
    bool ValidateAnimationConfig(const AnimationConfig& config);

    /**
     * @brief 验证目标视图
     * @param targetView 目标视图
     * @return 验证是否通过
     */
    bool ValidateTargetView(UIView* targetView);

    /**
     * @brief 配置插值器
     * @param animator 动画器
     * @param easing 缓动配置
     */
    void ConfigureInterpolator(Animator* animator, const AnimationEasing& easing);

    /**
     * @brief 注册运行中的动画器
     * @param targetView 目标视图
     * @param animator 动画器
     */
    void RegisterRunningAnimator(UIView* targetView, PropertyAnimator* animator);

    /**
     * @brief 注销运行中的动画器
     * @param targetView 目标视图
     * @param animator 动画器
     */
    void UnregisterRunningAnimator(UIView* targetView, PropertyAnimator* animator);

private:
    AnimationJsonParser parser_;                                    // JSON解析器
    List<AnimationConfig> animationConfigs_;                        // 动画配置列表
    List<AnimationPreset> presetConfigs_;                          // 预设配置列表
    List<AnimationSet> animationSets_;                             // 动画集合列表
    List<RunningAnimatorPair> runningAnimators_;                   // 运行中的动画器列表
    bool debugMode_;                                               // 调试模式
};

// 全局便捷函数，提供声明式动画管理的便捷接口

/**
 * @brief 加载动画配置文件
 * @param filePath JSON文件路径
 * @return 加载是否成功
 */
bool LoadAnimationConfig(const char* filePath);

/**
 * @brief 启动动画
 * @param animationId 动画ID
 * @param targetView 目标视图
 * @return 启动是否成功
 */
bool StartAnimation(const char* animationId, UIView* targetView);

/**
 * @brief 启动预设动画
 * @param presetName 预设名称
 * @param targetView 目标视图
 * @return 启动是否成功
 */
bool StartPresetAnimation(const char* presetName, UIView* targetView);

/**
 * @brief 停止指定视图的所有动画
 * @param targetView 目标视图
 */
void StopAllAnimations(UIView* targetView);

} // namespace OHOS

#endif // UI_LITE_ANIMATION_FACTORY_H