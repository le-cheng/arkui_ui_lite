

#ifndef GRAPHIC_LITE_PROPERTY_ANIMATOR_H
#define GRAPHIC_LITE_PROPERTY_ANIMATOR_H

#include "animator.h"
#include <algorithm>


namespace OHOS {

/**
 * @brief 可动画属性类
 *
 * 这个类直接接受UIView对象和属性类型，内部处理所有的类型转换和属性访问逻辑，
 * 使用起来更加简单直观。
 *
 * 主要特性：
 * - 直接操作UIView对象，无需复杂的适配器
 * - 自动处理int16_t与float之间的类型转换
 * - 支持常用的UI属性动画（位置、尺寸、透明度）
 * - 内置空指针检查和错误处理
 * - 轻量级设计，减少内存开销
 *
 * 使用示例：
 * @code
 * UIView* view = new UIView();
 *
 * // 创建X坐标动画属性
 * AnimatableProperty xProperty(view, ViewProperty::TRANSLATE_X);
 *
 * // 获取当前X坐标
 * float currentX = xProperty.getValue();
 *
 * // 设置新的X坐标
 * xProperty.setValue(100.0f);
 * @endcode
 */
class AnimatableProperty {
public:
    AnimatableProperty(UIView* view, AnimationProperty property);
    ~AnimatableProperty() = default;

    float getValue() const;
    void setValue(float value);
    bool isValid() const;
    AnimationProperty getPropertyType() const;
    UIView* getTargetView() const;

private:
    UIView* targetView_;
    AnimationProperty property_;
};

/**
 * @class PropertyAnimator
 * @brief 属性动画的具体实现
 *
 * 该类实现了对float类型属性的动画处理，与 Animator 基类保持一致的设计
 *
 * 设计特点：
 * - 完全类型安全：专门针对float类型优化
 * - 高效的插值计算，复用基类的时间管理
 * - 支持重复动画和反向播放
 * - 完整的事件通知机制
 * - 与 Animator 基类保持一致的生命周期管理
 *
 * 使用 Animator::ofProperty 工厂方法创建，不应直接实例化
 */

class PropertyAnimator : public Animator, public AnimatorCallback {
public:
    /**
     * @brief 构造函数
     * @param property 可动画属性（不获取所有权）
     * @param startValue 起始值
     * @param endValue 结束值
     * @param duration 持续时间（毫秒）
     */
    PropertyAnimator(AnimatableProperty* property, float startValue, float endValue, uint32_t duration)
        : Animator(this, nullptr, duration, false),
          property_(property),
          startValue_(startValue),
          endValue_(endValue),
          currentValue_(startValue)
    {
        if (property_ == nullptr) {
            SetState(STOP);
            return;
        }
    }

    /**
     * @brief 析构函数
     */
    ~PropertyAnimator() override;

    /**
     * @brief AnimatorCallback 接口实现 - 每帧更新回调
     * @param view UI视图（可能为空）
     */
    void Callback(UIView* view) override;

    /**
     * @brief 获取当前动画值
     * @return 当前插值结果
     */
    float getCurrentValue() const;

    /**
     * @brief 设置起始值
     * @param startValue 新的起始值
     */
    void setStartValue(const float& startValue) {
        startValue_ = startValue;
    }

    /**
     * @brief 设置结束值
     * @param endValue 新的结束值
     */
    void setEndValue(const float& endValue) {
        endValue_ = endValue;
    }

    /**
     * @brief 获取起始值
     * @return 起始值
     */
    const float& getStartValue() const {
        return startValue_;
    }

    /**
     * @brief 获取结束值
     * @return 结束值
     */
    const float& getEndValue() const {
        return endValue_;
    }

private:
    /**
     * @brief 插值计算辅助函数
     * @param start 起始值
     * @param end 结束值
     * @param factor 插值因子 [0.0, 1.0]
     * @return 插值结果
     */
    float interpolateValue(const float& start, const float& end, float factor) const;

    /** @brief 可动画属性指针（不拥有所有权） */
    AnimatableProperty* property_;
    /** @brief 动画起始值 */
    float startValue_;
    /** @brief 动画结束值 */
    float endValue_;
    /** @brief 当前动画值 */
    float currentValue_;


};

} // namespace OHOS

#endif // GRAPHIC_LITE_PROPERTY_ANIMATOR_H
       /** @} */

