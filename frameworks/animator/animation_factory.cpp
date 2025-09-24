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

#include "animator/animation_factory.h"
#include "animator/property_animator.h"
#include "components/ui_view.h"
#include "gfx_utils/graphic_log.h"
#include <algorithm>
#include <cstdio>
#include <cstring>

namespace OHOS {

// 单例实现
AnimationFactory& AnimationFactory::GetInstance()
{
    static AnimationFactory instance;
    return instance;
}

AnimationFactory::~AnimationFactory()
{
    // 清理所有运行中的动画器
    ListNode<RunningAnimatorPair>* node = runningAnimators_.Head();
    while (node != nullptr && node != runningAnimators_.End()) {
        ListNode<PropertyAnimator*>* animatorNode = node->data_.animators.Head();
        while (animatorNode != nullptr && animatorNode != node->data_.animators.End()) {
            if (animatorNode->data_ != nullptr) {
                animatorNode->data_->Stop();
                delete animatorNode->data_;
            }
            animatorNode = animatorNode->next_;
        }
        node = node->next_;
    }
    runningAnimators_.Clear();
}

// JSON配置加载
bool AnimationFactory::LoadAnimationsFromFile(const char* filePath)
{
    AnimationDocument document;
    if (!parser_.ParseFromFile(filePath, document)) {
        printf("[AnimationFactory Error]: Failed to parse animation file: %s\n", filePath);
        return false;
    }

    return ProcessAnimationDocument(document);
}

bool AnimationFactory::LoadAnimationsFromString(const char* jsonString)
{
    AnimationDocument document;
    printf("[DEBUG] %s : %s\n", __func__, jsonString);
    if (!parser_.ParseFromString(jsonString, document)) {
        printf("[AnimationFactory Error]: Failed to parse animation string\n");
        return false;
    }

    printf("[DEBUG] %s : Starting ProcessAnimationDocument\n", __func__);
    bool result = ProcessAnimationDocument(document);
    printf("[DEBUG] LoadAnimationsFromString: ProcessAnimationDocument completed with result: %s\n",
           result ? "true" : "false");
    return result;
}

bool AnimationFactory::ProcessAnimationDocument(const AnimationDocument& document)
{
    printf("[DEBUG] ProcessAnimationDocument: Starting to process animation document\n");

    // 加载动画配置
    ListNode<AnimationConfig>* configNode = document.animations.Head();
    const ListNode<AnimationConfig>* endNode = document.animations.End();
    printf("[DEBUG] ProcessAnimationDocument: Got animations head node: %p, end node: %p\n", (void*)configNode,
           (void*)endNode);

    int animationCount = 0;
    while (configNode != endNode) {
        printf("[DEBUG] ProcessAnimationDocument: Processing animation %d, node: %p\n", ++animationCount,
               (void*)configNode);

        // 添加安全检查，防止处理过多节点
        if (animationCount > 100) {
            printf("[DEBUG] ProcessAnimationDocument: Too many animations, breaking loop to prevent infinite loop\n");
            break;
        }

        const AnimationConfig& config = configNode->data_;
        animationConfigs_.PushBack(config);
        printf("[DEBUG] ProcessAnimationDocument: Moving to next animation node\n");

        configNode = configNode->next_;
        printf("[DEBUG] ProcessAnimationDocument: Next animation node: %p\n", (void*)configNode);
    }
    printf("[DEBUG] ProcessAnimationDocument: Finished processing %d animations\n", animationCount);

    // 加载预设配置
    ListNode<AnimationPreset>* presetNode = document.presets.Head();
    const ListNode<AnimationPreset>* presetEndNode = document.presets.End();
    printf("[DEBUG] ProcessAnimationDocument: Got presets head node: %p, end node: %p\n", (void*)presetNode,
           (void*)presetEndNode);
    int presetCount = 0;
    while (presetNode != presetEndNode) {
        printf("[DEBUG] ProcessAnimationDocument: Processing preset %d, node: %p\n", ++presetCount, (void*)presetNode);
        const AnimationPreset& preset = presetNode->data_;
        presetConfigs_.PushBack(preset);
        printf("[DEBUG] ProcessAnimationDocument: Moving to next preset node\n");
        presetNode = presetNode->next_;
        printf("[DEBUG] ProcessAnimationDocument: Next preset node: %p\n", (void*)presetNode);
    }
    printf("[DEBUG] ProcessAnimationDocument: Finished processing %d presets\n", presetCount);

    // 加载动画集合
    ListNode<AnimationSet>* setNode = document.animationSets.Head();
    const ListNode<AnimationSet>* setEndNode = document.animationSets.End();
    printf("[DEBUG] ProcessAnimationDocument: Got animation sets head node: %p, end node: %p\n", (void*)setNode,
           (void*)setEndNode);
    int setCount = 0;
    while (setNode != setEndNode) {
        printf("[DEBUG] ProcessAnimationDocument: Processing animation set %d, node: %p\n", ++setCount, (void*)setNode);
        const AnimationSet& animSet = setNode->data_;
        animationSets_.PushBack(animSet);
        printf("[DEBUG] ProcessAnimationDocument: Moving to next animation set node\n");
        setNode = setNode->next_;
        printf("[DEBUG] ProcessAnimationDocument: Next animation set node: %p\n", (void*)setNode);
    }
    printf("[DEBUG] ProcessAnimationDocument: Finished processing %d animation sets\n", setCount);
    printf("[DEBUG] ProcessAnimationDocument: Returning true\n");

    return true;
}

// 根据ID创建动画器
PropertyAnimator* AnimationFactory::CreateAnimator(const char* animationId, UIView* targetView)
{
    // 在动画配置列表中查找匹配的配置
    ListNode<AnimationConfig>* node = animationConfigs_.Head();
    while (node != nullptr) {
        if (node->data_.id != nullptr && strcmp(node->data_.id, animationId) == 0) {
            return CreateAnimator(node->data_, targetView);
        }
        node = node->next_;
    }

    printf("[AnimationFactory Error]: Animation not found: %s\n", animationId);
    return nullptr;
}

PropertyAnimator* AnimationFactory::CreateAnimatorFromPreset(const char* presetName, UIView* targetView)
{
    // 在预设配置列表中查找匹配的预设
    ListNode<AnimationPreset>* node = presetConfigs_.Head();
    while (node != nullptr) {
        if (node->data_.name != nullptr && strcmp(node->data_.name, presetName) == 0) {
            return CreateAnimatorFromPreset(node->data_, targetView);
        }
        node = node->next_;
    }

    printf("[AnimationFactory Error]: Preset not found: %s\n", presetName);
    return nullptr;
}

AnimationGroup* AnimationFactory::CreateAnimationSet(const char* setId, UIView* targetView)
{
    // 在动画集合列表中查找匹配的集合
    ListNode<AnimationSet>* node = animationSets_.Head();
    while (node != nullptr) {
        if (node->data_.id != nullptr && strcmp(node->data_.id, setId) == 0) {
            if (node->data_.type != nullptr && strcmp(node->data_.type, "sequential") == 0) {
                return CreateSequentialAnimationGroup(node->data_, targetView, &animationConfigs_);
            } else {
                return CreateParallelAnimationGroup(node->data_, targetView, &animationConfigs_);
            }
        }
        node = node->next_;
    }

    printf("[AnimationFactory Error]: Animation set not found: %s\n", setId);
    return nullptr;
}

PropertyAnimator* AnimationFactory::CreateAnimator(const AnimationConfig& config, UIView* targetView)
{
    if (!ValidateAnimationConfig(config) || !ValidateTargetView(targetView)) {
        return nullptr;
    }

    AnimatableProperty* property = new AnimatableProperty(targetView, config.target.property);

    PropertyAnimator* animator =
        new PropertyAnimator(property, config.target.startValue, config.target.endValue, config.timing.duration);

    if (animator == nullptr) {
        delete property;
        return nullptr;
    }

    // 设置延迟时间
    if (config.timing.delay > 0) {
        animator->setDelay(config.timing.delay);
    }

    // 设置重复参数
    if (config.timing.repeatCount > 0) { // repeatCount为0时运行一次不重复，>0时需要重复，1时重复一次即运行两次
        animator->setRepeatCount(config.timing.repeatCount);
        animator->setRepeatMode(config.timing.repeatMode);
    }

    // 设置插值器 - 使用完整的缓动配置
    ConfigureInterpolator(animator, config.easing);

    return animator;
}

void AnimationFactory::ConfigureInterpolator(Animator* animator, const AnimationEasing& easing)
{
    if (!animator) {
        return;
    }

    if (easing.type == EasingType::BEZIER_CUSTOM) { // 处理贝塞尔曲线插值器
        if (easing.controlPoints.Size() >= 4) {
            ListNode<float>* node = easing.controlPoints.Head();
            float p0 = node->data_;
            node = node->next_;
            float p1 = node->data_;
            node = node->next_;
            float p2 = node->data_;
            node = node->next_;
            float p3 = node->data_;
            animator->SetCustomBezierInterpolator(p0, p1, p2, p3);
        } else {
            animator->SetInterpolator(EasingType::BEZIER_EASE_IN_OUT);
        }
        return;
    } else if (easing.type == EasingType::BACK_EASE_IN || easing.type == EasingType::BACK_EASE_OUT ||
               easing.type == EasingType::BACK_EASE_IN_OUT) {
        if (easing.overshoot <= 1) {
            animator->SetBackEaseInterpolator(easing.type);
        } else {
            animator->SetBackEaseInterpolator(easing.type, easing.overshoot);
        }

    } else {
        animator->SetInterpolator(easing.type);
    }
}

PropertyAnimator* AnimationFactory::CreateAnimatorFromPreset(const AnimationPreset& preset, UIView* targetView)
{
    if (!ValidateTargetView(targetView)) {
        return nullptr;
    }

    // 将预设转换为完整配置
    AnimationConfig config;
    config.target.property = preset.property;
    config.target.startValue = preset.from;
    config.target.endValue = preset.to;
    config.timing.duration = preset.duration;
    config.easing.type = StringToEasingType(preset.easing);

    return CreateAnimator(config, targetView);
}

AnimationGroup* AnimationFactory::CreateSequentialAnimationGroup(const AnimationSet& animationSet,
                                                                 UIView* targetView,
                                                                 List<AnimationConfig>* animationList)
{
    if (!ValidateTargetView(targetView)) {
        return nullptr;
    }

    SequentialAnimationGroup* group = new SequentialAnimationGroup();
    if (group == nullptr) {
        printf("[AnimationFactory Error]: 内存分配失败\n");
        return nullptr;
    }

    // 顺序添加动画
    ListNode<char*>* animNode = animationSet.animations.Head();
    while (animNode != nullptr) {
        const char* animationId = animNode->data_;
        // 在动画配置列表中查找匹配的配置
        ListNode<AnimationConfig>* node = animationList->Head();
        bool found = false;
        while (node != nullptr) {
            if (node->data_.id != nullptr && strcmp(node->data_.id, animationId) == 0) {
                PropertyAnimator* animator = CreateAnimator(node->data_, targetView);
                if (animator != nullptr) {
                    group->AddAnimation(animator);
                    found = true;
                    break;
                } else {
                    delete group;
                    printf("[AnimationFactory Error]: 创建动画失败: %s\n", animationId);
                    return nullptr;
                }
            }
            node = node->next_;
        }

        if (!found) {
            delete group;
            printf("[AnimationFactory Error]: 未找到动画配置: %s\n", animationId);
            return nullptr;
        }
        animNode = animNode->next_;
    }

    return group;
}

AnimationGroup* AnimationFactory::CreateParallelAnimationGroup(const AnimationSet& animationSet,
                                                               UIView* targetView,
                                                               List<AnimationConfig>* animationList)
{
    if (!ValidateTargetView(targetView)) {
        return nullptr;
    }

    ParallelAnimationGroup* group = new ParallelAnimationGroup();
    if (group == nullptr) {
        printf("[AnimationFactory Error]: 内存分配失败\n");
        return nullptr;
    }

    // 并行添加动画
    ListNode<char*>* animNode = animationSet.animations.Head();
    while (animNode != nullptr) {
        const char* animationId = animNode->data_;
        // 在动画配置列表中查找匹配的配置
        ListNode<AnimationConfig>* node = animationList->Head();
        bool found = false;
        while (node != nullptr) {
            if (node->data_.id != nullptr && strcmp(node->data_.id, animationId) == 0) {
                PropertyAnimator* animator = CreateAnimator(node->data_, targetView);
                if (animator != nullptr) {
                    group->AddAnimation(animator);
                    found = true;
                    break;
                } else {
                    delete group;
                    printf("[AnimationFactory Error]: 创建动画失败: %s\n", animationId);
                    return nullptr;
                }
            }
            node = node->next_;
        }

        if (!found) {
            delete group;
            printf("[AnimationFactory Error]: 未找到动画配置: %s\n", animationId);
            return nullptr;
        }
        animNode = animNode->next_;
    }

    return group;
}

bool AnimationFactory::SetAnimationProperty(PropertyAnimator* animator,
                                            AnimationProperty property,
                                            float startValue,
                                            float endValue)
{
    if (animator == nullptr) {
        printf("[AnimationFactory Error]: 动画器为空\n");
        return false;
    }

    // PropertyAnimator使用构造函数设置起始值和结束值
    // 属性类型通过AnimatableProperty在创建时确定
    // 这里只需要设置起始值和结束值
    animator->setStartValue(startValue);
    animator->setEndValue(endValue);

    return true;
}

bool AnimationFactory::ValidateAnimationConfig(const AnimationConfig& config)
{
    if (config.target.property == AnimationProperty::UNKNOWN) {
        printf("[AnimationFactory Error]: 未知的动画属性\n");
        return false;
    }

    if (config.timing.duration == 0) {
        printf("[AnimationFactory Error]: 动画持续时间不能为0\n");
        return false;
    }

    return true;
}

bool AnimationFactory::ValidateTargetView(UIView* targetView)
{
    if (targetView == nullptr) {
        printf("[AnimationFactory Error]: 目标视图为空\n");
        return false;
    }

    return true;
}

// 声明式动画管理功能
bool AnimationFactory::StartAnimation(const char* animationId, UIView* targetView)
{
    PropertyAnimator* animator = CreateAnimator(animationId, targetView);
    if (animator == nullptr) {
        return false;
    }

    RegisterRunningAnimator(targetView, animator);
    animator->Start();
    return true;
}

bool AnimationFactory::StartPresetAnimation(const char* presetName, UIView* targetView)
{
    PropertyAnimator* animator = CreateAnimatorFromPreset(presetName, targetView);
    if (animator == nullptr) {
        return false;
    }

    RegisterRunningAnimator(targetView, animator);
    animator->Start();
    return true;
}

bool AnimationFactory::StartAnimationSet(const char* setId, UIView* targetView)
{
    AnimationGroup* group = CreateAnimationSet(setId, targetView);
    if (group == nullptr) {
        return false;
    }

    group->Start();
    return true;
}

void AnimationFactory::StopAllAnimations(UIView* targetView)
{
    // 查找指定视图的动画器
    ListNode<RunningAnimatorPair>* node = runningAnimators_.Head();
    while (node != nullptr) {
        if (node->data_.view == targetView) {
            // 停止并删除所有动画器
            ListNode<PropertyAnimator*>* animatorNode = node->data_.animators.Head();
            while (animatorNode != nullptr) {
                if (animatorNode->data_ != nullptr) {
                    animatorNode->data_->Stop();
                    delete animatorNode->data_;
                }
                animatorNode = animatorNode->next_;
            }
            // 移除该视图节点
            runningAnimators_.Remove(node);
            break;
        }
        node = node->next_;
    }
}

void AnimationFactory::PauseAllAnimations(UIView* targetView)
{
    // 查找指定视图的动画器
    ListNode<RunningAnimatorPair>* node = runningAnimators_.Head();
    while (node != nullptr) {
        if (node->data_.view == targetView) {
            // 暂停所有动画器
            ListNode<PropertyAnimator*>* animatorNode = node->data_.animators.Head();
            while (animatorNode != nullptr) {
                if (animatorNode->data_ != nullptr) {
                    animatorNode->data_->Pause();
                }
                animatorNode = animatorNode->next_;
            }
            break;
        }
        node = node->next_;
    }
}

void AnimationFactory::ResumeAllAnimations(UIView* targetView)
{
    // 查找指定视图的动画器
    ListNode<RunningAnimatorPair>* node = runningAnimators_.Head();
    while (node != nullptr) {
        if (node->data_.view == targetView) {
            // 恢复所有动画器
            ListNode<PropertyAnimator*>* animatorNode = node->data_.animators.Head();
            while (animatorNode != nullptr) {
                if (animatorNode->data_ != nullptr) {
                    animatorNode->data_->Resume();
                }
                animatorNode = animatorNode->next_;
            }
            break;
        }
        node = node->next_;
    }
}

List<const char*> AnimationFactory::GetLoadedAnimations() const
{
    List<const char*> keys;
    ListNode<AnimationConfig>* node = animationConfigs_.Head();
    while (node != nullptr) {
        if (node->data_.id != nullptr) {
            keys.PushBack(node->data_.id);
        }
        node = node->next_;
    }
    return keys;
}

List<const char*> AnimationFactory::GetLoadedPresets() const
{
    List<const char*> keys;
    ListNode<AnimationPreset>* node = presetConfigs_.Head();
    while (node != nullptr) {
        if (node->data_.name != nullptr) {
            keys.PushBack(node->data_.name);
        }
        node = node->next_;
    }
    return keys;
}

List<const char*> AnimationFactory::GetLoadedAnimationSets() const
{
    List<const char*> keys;
    ListNode<AnimationSet>* node = animationSets_.Head();
    while (node != nullptr) {
        if (node->data_.id != nullptr) {
            keys.PushBack(node->data_.id);
        }
        node = node->next_;
    }
    return keys;
}

void AnimationFactory::ClearAllConfigurations()
{
    // 停止所有运行中的动画
    ListNode<RunningAnimatorPair>* node = runningAnimators_.Head();
    while (node != nullptr && node != runningAnimators_.End()) {
        // 停止并删除该视图的所有动画器
        ListNode<PropertyAnimator*>* animatorNode = node->data_.animators.Head();
        while (animatorNode != nullptr && animatorNode != node->data_.animators.End()) {
            if (animatorNode->data_ != nullptr) {
                animatorNode->data_->Stop();
                delete animatorNode->data_;
            }
            animatorNode = animatorNode->next_;
        }
        node = node->next_;
    }
    runningAnimators_.Clear();

    // 清除所有配置
    animationConfigs_.Clear();
    presetConfigs_.Clear();
    animationSets_.Clear();
}

void AnimationFactory::RegisterRunningAnimator(UIView* targetView, PropertyAnimator* animator)
{
    if (targetView != nullptr && animator != nullptr) {
        // 查找是否已存在该视图的动画器列表
        ListNode<RunningAnimatorPair>* node = runningAnimators_.Head();
        while (node != nullptr) {
            if (node->data_.view == targetView) {
                // 找到了，添加到现有列表
                node->data_.animators.PushBack(animator);
                return;
            }
            node = node->next_;
        }

        // 没找到，创建新的键值对
        RunningAnimatorPair* pair = new RunningAnimatorPair();
        pair->view = targetView;
        pair->animators.PushBack(animator);
        runningAnimators_.PushBack(*pair);
    }
}

void AnimationFactory::UnregisterRunningAnimator(UIView* targetView, PropertyAnimator* animator)
{
    // 查找指定视图的动画器列表
    ListNode<RunningAnimatorPair>* node = runningAnimators_.Head();
    while (node != nullptr) {
        if (node->data_.view == targetView) {
            // 从动画器列表中移除指定动画器
            ListNode<PropertyAnimator*>* animatorNode = node->data_.animators.Head();
            while (animatorNode != nullptr) {
                if (animatorNode->data_ == animator) {
                    node->data_.animators.Remove(animatorNode);
                    break;
                }
                animatorNode = animatorNode->next_;
            }

            // 如果动画器列表为空，移除整个视图节点
            if (node->data_.animators.Size() == 0) {
                runningAnimators_.Remove(node);
            }
            break;
        }
        node = node->next_;
    }
}

// 便捷函数实现
bool LoadAnimationConfig(const char* filePath)
{
    return AnimationFactory::GetInstance().LoadAnimationsFromFile(filePath);
}

bool StartAnimation(const char* animationId, UIView* targetView)
{
    return AnimationFactory::GetInstance().StartAnimation(animationId, targetView);
}

bool StartPresetAnimation(const char* presetName, UIView* targetView)
{
    return AnimationFactory::GetInstance().StartPresetAnimation(presetName, targetView);
}

void StopAllAnimations(UIView* targetView)
{
    AnimationFactory::GetInstance().StopAllAnimations(targetView);
}

} // namespace OHOS