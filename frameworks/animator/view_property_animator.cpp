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

#include "animator/view_property_animator.h"
#include "components/ui_view.h"

namespace OHOS {

// ViewPropertySetter implementation
void ViewPropertySetter::SetProperty(void* target, int16_t value)
{
    UIView* view = static_cast<UIView*>(target);
    if (view == nullptr) {
        return;
    }
    
    switch (propertyType_) {
        case PROPERTY_X:
            view->SetX(value);
            break;
        case PROPERTY_Y:
            view->SetY(value);
            break;
        case PROPERTY_WIDTH:
            view->SetWidth(value);
            break;
        case PROPERTY_HEIGHT:
            view->SetHeight(value);
            break;
        case PROPERTY_OPACITY:
            view->SetOpaScale(static_cast<uint8_t>(value));
            break;
        case PROPERTY_TRANSLATION_X:
            // 平移通过修改位置实现
            view->SetX(view->GetOrigRect().GetX() + value);
            break;
        case PROPERTY_TRANSLATION_Y:
            // 平移通过修改位置实现
            view->SetY(view->GetOrigRect().GetY() + value);
            break;
        default:
            break;
    }
    
    // 触发重绘
    view->Invalidate();
}

// ViewFloatPropertySetter implementation
void ViewFloatPropertySetter::SetProperty(void* target, float value)
{
    UIView* view = static_cast<UIView*>(target);
    if (view == nullptr) {
        return;
    }
    
    switch (propertyType_) {
        case PROPERTY_SCALE_X:
        case PROPERTY_SCALE_Y:
            // 缩放需要通过变换矩阵实现，这里简化处理
            // 实际实现中需要使用TransformMap
            break;
        case PROPERTY_ROTATION:
            // 旋转需要通过变换矩阵实现
            break;
        default:
            break;
    }
    
    view->Invalidate();
}

// ViewPropertyAnimator implementation
ViewPropertyAnimator::~ViewPropertyAnimator()
{
    // 清理所有动画器
    ListNode<PropertyAnimator<int16_t>*>* animatorNode = animators_.Begin();
    while (animatorNode != animators_.End()) {
        delete animatorNode->data_;
        animatorNode = animatorNode->next_;
    }
    animators_.Clear();
    
    // 清理设置器
    ListNode<ViewPropertySetter*>* setterNode = setters_.Begin();
    while (setterNode != setters_.End()) {
        delete setterNode->data_;
        setterNode = setterNode->next_;
    }
    setters_.Clear();
    
    // 清理估值器
    ListNode<IntEvaluator*>* evaluatorNode = evaluators_.Begin();
    while (evaluatorNode != evaluators_.End()) {
        delete evaluatorNode->data_;
        evaluatorNode = evaluatorNode->next_;
    }
    evaluators_.Clear();
}

PropertyAnimator<int16_t>* ViewPropertyAnimator::Alpha(int16_t startAlpha, int16_t endAlpha, uint32_t duration)
{
    ViewPropertySetter* setter = new ViewPropertySetter(PROPERTY_OPACITY);
    IntEvaluator* evaluator = new IntEvaluator();
    PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>(
        view_, setter, evaluator, startAlpha, endAlpha, duration, false);
    
    setters_.PushBack(setter);
    evaluators_.PushBack(evaluator);
    animators_.PushBack(animator);
    
    return animator;
}

PropertyAnimator<int16_t>* ViewPropertyAnimator::TranslationX(int16_t startX, int16_t endX, uint32_t duration)
{
    ViewPropertySetter* setter = new ViewPropertySetter(PROPERTY_X);
    IntEvaluator* evaluator = new IntEvaluator();
    PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>(
        view_, setter, evaluator, startX, endX, duration, false);
    
    setters_.PushBack(setter);
    evaluators_.PushBack(evaluator);
    animators_.PushBack(animator);
    
    return animator;
}

PropertyAnimator<int16_t>* ViewPropertyAnimator::TranslationY(int16_t startY, int16_t endY, uint32_t duration)
{
    ViewPropertySetter* setter = new ViewPropertySetter(PROPERTY_Y);
    IntEvaluator* evaluator = new IntEvaluator();
    PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>(
        view_, setter, evaluator, startY, endY, duration, false);
    
    setters_.PushBack(setter);
    evaluators_.PushBack(evaluator);
    animators_.PushBack(animator);
    
    return animator;
}

PropertyAnimator<int16_t>* ViewPropertyAnimator::Width(int16_t startWidth, int16_t endWidth, uint32_t duration)
{
    ViewPropertySetter* setter = new ViewPropertySetter(PROPERTY_WIDTH);
    IntEvaluator* evaluator = new IntEvaluator();
    PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>(
        view_, setter, evaluator, startWidth, endWidth, duration, false);
    
    setters_.PushBack(setter);
    evaluators_.PushBack(evaluator);
    animators_.PushBack(animator);
    
    return animator;
}

PropertyAnimator<int16_t>* ViewPropertyAnimator::Height(int16_t startHeight, int16_t endHeight, uint32_t duration)
{
    ViewPropertySetter* setter = new ViewPropertySetter(PROPERTY_HEIGHT);
    IntEvaluator* evaluator = new IntEvaluator();
    PropertyAnimator<int16_t>* animator = new PropertyAnimator<int16_t>(
        view_, setter, evaluator, startHeight, endHeight, duration, false);
    
    setters_.PushBack(setter);
    evaluators_.PushBack(evaluator);
    animators_.PushBack(animator);
    
    return animator;
}

UIView* ViewPropertyAnimator::GetView() const
{
    return view_;
}

void ViewPropertyAnimator::StopAllAnimations()
{
    ListNode<PropertyAnimator<int16_t>*>* animatorNode = animators_.Begin();
    while (animatorNode != animators_.End()) {
        animatorNode->data_->Stop();
        animatorNode = animatorNode->next_;
    }
}

ViewPropertyAnimator* ViewPropertyAnimator::Animate(UIView* view)
{
    return new ViewPropertyAnimator(view);
}

} // namespace OHOS