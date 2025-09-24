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

#ifndef UI_LITE_ANIMATION_JSON_PARSER_H
#define UI_LITE_ANIMATION_JSON_PARSER_H

#include "animator/animation_config.h"
#include "cJSON.h"
#include <cstring>
#include <cstdlib>

namespace OHOS {

/**
 * @brief 动画JSON解析器类
 * 负责将JSON配置文件解析为AnimationConfig对象
 */
class AnimationJsonParser {
public:
    /**
     * @brief 构造函数
     */
    AnimationJsonParser() = default;

    /**
     * @brief 析构函数
     */
    ~AnimationJsonParser() = default;

    /**
     * @brief 从JSON字符串解析动画配置文档
     * @param jsonString JSON字符串
     * @param document 输出的动画配置文档
     * @return 解析是否成功
     */
    bool ParseFromString(const char* jsonString, AnimationDocument& document);

    /**
     * @brief 从JSON文件解析动画配置文档
     * @param filePath JSON文件路径
     * @param document 输出的动画配置文档
     * @return 解析是否成功
     */
    bool ParseFromFile(const char* filePath, AnimationDocument& document);

    /**
     * @brief 解析单个动画配置
     * @param animationJson 动画JSON对象
     * @param config 输出的动画配置
     * @return 解析是否成功
     */
    bool ParseAnimationConfig(const cJSON* animationJson, AnimationConfig& config);

    /**
     * @brief 解析动画集合配置
     * @param setJson 动画集合JSON对象
     * @param animationSet 输出的动画集合配置
     * @return 解析是否成功
     */
    bool ParseAnimationSet(const cJSON* setJson, AnimationSet& animationSet);

    /**
     * @brief 解析动画预设配置
     * @param presetJson 预设JSON对象
     * @param preset 输出的预设配置
     * @return 解析是否成功
     */
    bool ParseAnimationPreset(const cJSON* presetJson, AnimationPreset& preset);

private:


    /**
     * @brief 安全获取JSON字符串值
     * @param json JSON对象
     * @param key 键名
     * @param defaultValue 默认值
     * @return 字符串值
     */
    const char* GetJsonString(const cJSON* json, const char* key, const char* defaultValue = "");

    /**
     * @brief 安全获取JSON数值
     * @param json JSON对象
     * @param key 键名
     * @param defaultValue 默认值
     * @return 数值
     */
    double GetJsonNumber(const cJSON* json, const char* key, double defaultValue = 0.0);

    /**
     * @brief 安全获取JSON整数值
     * @param json JSON对象
     * @param key 键名
     * @param defaultValue 默认值
     * @return 整数值
     */
    int GetJsonInt(const cJSON* json, const char* key, int defaultValue = 0);

    /**
     * @brief 安全获取JSON布尔值
     * @param json JSON对象
     * @param key 键名
     * @param defaultValue 默认值
     * @return 布尔值
     */
    bool GetJsonBool(const cJSON* json, const char* key, bool defaultValue = false);

    /**
     * @brief 读取文件内容
     * @param filePath 文件路径
     * @return 文件内容字符串，需要调用者释放内存
     */
    char* ReadFileContent(const char* filePath);

private:
    char* lastError_;  // 最后的错误信息
};

} // namespace OHOS

#endif // UI_LITE_ANIMATION_JSON_PARSER_H