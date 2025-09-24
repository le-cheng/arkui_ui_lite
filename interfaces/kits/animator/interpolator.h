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
 * @brief Defines UI animation effects and provides matched curves.
 *
 * @since 1.0
 * @version 1.0
 */

/**
 * @file Interpolator.h
 *
 * @brief Defines a unified interface for animation interpolation and easing functions.
 *
 * @since 1.0
 * @version 1.0
 */

#ifndef GRAPHIC_LITE_INTERPOLATOR_H
#define GRAPHIC_LITE_INTERPOLATOR_H

#include "animator/easing_equation.h"
#include "animator/interpolation.h"
// #include "gfx_utils/heap_base.h"
#include <cstdint>

namespace OHOS {

/**
 * @brief Enumeration of available easing types.
 *
 * @since 1.0
 * @version 1.0
 */
enum class EasingType {
    LINEAR,
    QUAD_EASE_IN,
    QUAD_EASE_OUT,
    QUAD_EASE_IN_OUT,
    CUBIC_EASE_IN,
    CUBIC_EASE_OUT,
    CUBIC_EASE_IN_OUT,
    QUINT_EASE_IN,
    QUINT_EASE_OUT,
    QUINT_EASE_IN_OUT,
    SINE_EASE_IN,
    SINE_EASE_OUT,
    SINE_EASE_IN_OUT,
    CIRC_EASE_IN,
    CIRC_EASE_OUT,
    CIRC_EASE_IN_OUT,
    BACK_EASE_IN,
    BACK_EASE_OUT,
    BACK_EASE_IN_OUT,
    BEZIER_CUSTOM,
    BEZIER_EASE_IN_OUT,  // 标准贝塞尔缓入缓出曲线
    BEZIER_BOUNCE        // 贝塞尔弹跳效果曲线
};

/**
 * @brief Enumeration of interpolation types.
 *
 * @since 1.0
 * @version 1.0
 */
enum class InterpolationType { BEZIER_INT16, BEZIER_FLOAT, BEZIER_2D };

/**
 * @brief Structure for Bezier curve parameters.
 *
 * @since 1.0
 * @version 1.0
 */
struct BezierParams {
    float x1;
    float y1;
    float x2;
    float y2;

    BezierParams(float x1 = 0.0f, float y1 = 0.0f, float x2 = 1.0f, float y2 = 1.0f) : x1(x1), y1(y1), x2(x2), y2(y2) {}
};

/**
 * @brief Unified interpolator class that provides various easing and interpolation functions.
 *
 * This class serves as a facade for the existing EasingEquation and Interpolation classes,
 * providing a simplified and unified interface for animation calculations.
 *
 * @since 1.0
 * @version 1.0
 */
class Interpolator : public HeapBase {
public:
    /**
     * @brief Default constructor.
     *
     * @since 1.0
     * @version 1.0
     */
    Interpolator();

    /**
     * @brief Constructor with easing type.
     *
     * @param easingType The easing type to use for interpolation.
     * @since 1.0
     * @version 1.0
     */
    explicit Interpolator(EasingType easingType);

    /**
     * @brief Constructor with custom Bezier parameters.
     *
     * @param bezierParams Custom Bezier curve parameters.
     * @since 1.0
     * @version 1.0
     */
    explicit Interpolator(const BezierParams& bezierParams);

    /**
     * @brief Destructor.
     *
     * @since 1.0
     * @version 1.0
     */
    virtual ~Interpolator() = default;

    /**
     * @brief Sets the easing type.
     *
     * @param easingType The easing type to set.
     * @since 1.0
     * @version 1.0
     */
    void SetEasingType(EasingType easingType);

    /**
     * @brief Sets custom Bezier parameters.
     *
     * @param bezierParams The Bezier parameters to set.
     * @since 1.0
     * @version 1.0
     */
    void SetBezierParams(const BezierParams& bezierParams);

    /**
     * @brief Sets the back overshoot parameter for back easing functions.
     *
     * @param overshoot The overshoot value (recommended range: 1.0 to 4.0).
     * @since 1.0
     * @version 1.0
     */
    void SetBackOvershoot(double overshoot);

    /**
     * @brief Calculates interpolated value using the current easing function.
     *
     * @param startPos Start position/value.
     * @param endPos End position/value.
     * @param curTime Current time.
     * @param durationTime Total duration.
     * @return Interpolated value at current time.
     * @since 1.0
     * @version 1.0
     */
    int16_t Interpolate(int16_t startPos, int16_t endPos, uint16_t curTime, uint16_t durationTime);

    /**
     * @brief Calculates interpolated value using normalized time (0.0 to 1.0).
     *
     * @param startValue Start value.
     * @param endValue End value.
     * @param normalizedTime Time normalized to [0.0, 1.0].
     * @return Interpolated value at normalized time.
     * @since 1.0
     * @version 1.0
     */
    float InterpolateNormalized(float startValue, float endValue, float normalizedTime);

    /**
     * @brief Calculates Bezier interpolation with int16_t values.
     *
     * @param t Current change rate [0, 1024].
     * @param u0 Start point coordinates [0, 1024].
     * @param u1 First control point coordinates [0, 1024].
     * @param u2 Second control point coordinates [0, 1024].
     * @param u3 End point coordinates [0, 1024].
     * @return Interpolated coordinates.
     * @since 1.0
     * @version 1.0
     */
    static int16_t BezierInterpolate(int16_t t, int16_t u0, int16_t u1, int16_t u2, int16_t u3);

    /**
     * @brief Calculates Bezier interpolation with float values.
     *
     * @param t Current change rate [0.0, 1.0].
     * @param u0 Start point coordinates [0.0, 1.0].
     * @param u1 First control point coordinates [0.0, 1.0].
     * @param u2 Second control point coordinates [0.0, 1.0].
     * @param u3 End point coordinates [0.0, 1.0].
     * @return Interpolated coordinates.
     * @since 1.0
     * @version 1.0
     */
    static float BezierInterpolate(float t, float u0, float u1, float u2, float u3);

    /**
     * @brief Calculates 2D Bezier interpolation for custom curves.
     *
     * @param x Input x coordinate [0.0, 1.0].
     * @param x1 First control point x coordinate [0.0, 1.0].
     * @param y1 First control point y coordinate [0.0, 1.0].
     * @param x2 Second control point x coordinate [0.0, 1.0].
     * @param y2 Second control point y coordinate [0.0, 1.0].
     * @return Corresponding y coordinate.
     * @since 1.0
     * @version 1.0
     */
    static float BezierInterpolate2D(float x, float x1, float y1, float x2, float y2);

    /**
     * @brief Creates an interpolator with specified easing type.
     *
     * @param easingType The easing type.
     * @return Pointer to the created interpolator.
     * @since 1.0
     * @version 1.0
     */
    static Interpolator* Create(EasingType easingType);

    /**
     * @brief Creates an interpolator with custom Bezier parameters.
     *
     * @param bezierParams Custom Bezier curve parameters.
     * @return Pointer to the created interpolator.
     * @since 1.0
     * @version 1.0
     */
    static Interpolator* Create(const BezierParams& bezierParams);

private:
    EasingType easingType_;
    BezierParams bezierParams_;

    /**
     * @brief Gets the corresponding easing function pointer.
     *
     * @return Pointer to the easing function.
     */
    EasingFunc GetEasingFunction() const;
};

} // namespace OHOS
#endif // GRAPHIC_LITE_INTERPOLATOR_H
       /**
        * @}
        */