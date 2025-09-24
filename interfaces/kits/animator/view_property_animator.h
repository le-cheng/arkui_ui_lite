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

/**
 * @addtogroup UI_Animator
 * @{
 *
 * @brief 定义UI视图属性动画效果。
 *
 * @since 1.0
 * @version 1.0
 */

/**
 * @file view_property_animator.h
 *
 * @brief 定义视图属性动画器的接口和实现。
 *
 * @since 1.0
 * @version 1.0
 */

#ifndef GRAPHIC_LITE_VIEW_PROPERTY_ANIMATOR_H
#define GRAPHIC_LITE_VIEW_PROPERTY_ANIMATOR_H

#include "animator/property_animator.h"
#include "components/ui_view.h"
#include "gfx_utils/list.h"

namespace OHOS {

/**
 * @brief 视图属性类型枚举
 */
enum ViewPropertyType {
    PROPERTY_X = 0,         // X坐标
    PROPERTY_Y,             // Y坐标
    PROPERTY_WIDTH,         // 宽度
    PROPERTY_HEIGHT,        // 高度
    PROPERTY_OPACITY,       // 透明度
    PROPERTY_ROTATION,      // 旋转角度
    PROPERTY_SCALE_X,       // X轴缩放
    PROPERTY_SCALE_Y,       // Y轴缩放
    PROPERTY_TRANSLATION_X, // X轴平移
    PROPERTY_TRANSLATION_Y  // Y轴平移
};

/**
 * @brief UIView属性设置器基类
 */
class ViewPropertySetter : public PropertySetter<int16_t> {
public:
    ViewPropertySetter(ViewPropertyType propertyType) : propertyType_(propertyType) {}
    
    void SetProperty(void* target, int16_t value) override;
    
private:
    ViewPropertyType propertyType_;
};

/**
 * @brief 浮点型UIView属性设置器
 */
class ViewFloatPropertySetter : public PropertySetter<float> {
public:
    ViewFloatPropertySetter(ViewPropertyType propertyType) : propertyType_(propertyType) {}
    
    void SetProperty(void* target, float value) override;
    
private:
    ViewPropertyType propertyType_;
};

/**
 * @brief 视图属性动画器
 *
 * 专门用于UIView属性动画的便捷类
 *
 * @since 1.0
 * @version 1.0
 */
class ViewPropertyAnimator {
public:
    /**
     * @brief 构造函数
     *
     * @param view 目标视图
     */
    explicit ViewPropertyAnimator(UIView* view) : view_(view) {}
    
    /**
     * @brief 析构函数
     */
    ~ViewPropertyAnimator();
    
    /**
     * @brief 创建透明度动画
     *
     * @param startAlpha 起始透明度 (0-255)
     * @param endAlpha 结束透明度 (0-255)
     * @param duration 动画时长(毫秒)
     * @return 属性动画器指针
     */
    PropertyAnimator<int16_t>* Alpha(int16_t startAlpha, int16_t endAlpha, uint32_t duration);
    
    /**
     * @brief 创建X轴平移动画
     *
     * @param startX 起始X坐标
     * @param endX 结束X坐标
     * @param duration 动画时长(毫秒)
     * @return 属性动画器指针
     */
    PropertyAnimator<int16_t>* TranslationX(int16_t startX, int16_t endX, uint32_t duration);
    
    /**
     * @brief 创建Y轴平移动画
     *
     * @param startY 起始Y坐标
     * @param endY 结束Y坐标
     * @param duration 动画时长(毫秒)
     * @return 属性动画器指针
     */
    PropertyAnimator<int16_t>* TranslationY(int16_t startY, int16_t endY, uint32_t duration);
    
    /**
     * @brief 创建宽度动画
     *
     * @param startWidth 起始宽度
     * @param endWidth 结束宽度
     * @param duration 动画时长(毫秒)
     * @return 属性动画器指针
     */
    PropertyAnimator<int16_t>* Width(int16_t startWidth, int16_t endWidth, uint32_t duration);
    
    /**
     * @brief 创建高度动画
     *
     * @param startHeight 起始高度
     * @param endHeight 结束高度
     * @param duration 动画时长(毫秒)
     * @return 属性动画器指针
     */
    PropertyAnimator<int16_t>* Height(int16_t startHeight, int16_t endHeight, uint32_t duration);
    
    /**
     * @brief 获取目标视图
     *
     * @return 目标视图指针
     */
    UIView* GetView() const;
    
    /**
     * @brief 停止所有动画
     */
    void StopAllAnimations();
    
    // 静态工厂方法
    
    /**
     * @brief 创建视图属性动画器
     *
     * @param view 目标视图
     * @return 视图属性动画器指针
     */
    static ViewPropertyAnimator* Animate(UIView* view);
    
private:
    UIView* view_;                                      // 目标视图
    List<PropertyAnimator<int16_t>*> animators_;        // 动画器列表
    List<ViewPropertySetter*> setters_;                 // 设置器列表
    List<IntEvaluator*> evaluators_;                    // 估值器列表
};

} // namespace OHOS

#endif // GRAPHIC_LITE_VIEW_PROPERTY_ANIMATOR_H
/** @} */