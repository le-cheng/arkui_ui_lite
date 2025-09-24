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

#include "animator/animation_json_parser.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace OHOS {

bool AnimationJsonParser::ParseFromString(const char* jsonString, AnimationDocument& document)
{
    printf("[AnimationJsonParser] 开始解析JSON字符串\n");

    if (jsonString == nullptr || strlen(jsonString) == 0) {
        printf("[AnimationJsonParser Error] JSON字符串为空或nullptr\n");
        return false;
    }

    printf("[AnimationJsonParser] JSON字符串长度: %zu\n", strlen(jsonString));
    printf("[AnimationJsonParser] JSON内容: %.200s%s\n", jsonString, strlen(jsonString) > 200 ? "..." : "");

    cJSON* root = cJSON_Parse(jsonString);
    if (root == nullptr) {
        const char* error = cJSON_GetErrorPtr();
        printf("[AnimationJsonParser Error] JSON解析失败: %s\n", error ? error : "未知错误");
        return false;
    }

    printf("[AnimationJsonParser] JSON解析成功，开始处理各个字段\n");
    cJSON_Print(root);

    bool success = true;
    // 解析schema和description
    printf("[AnimationJsonParser] 解析schema和description字段\n");
    const char* schemaStr = GetJsonString(root, "$schema");
    const char* descStr = GetJsonString(root, "description");
    document.schema = (schemaStr && strlen(schemaStr) > 0) ? SafeStringDup(schemaStr) : nullptr;
    document.description = (descStr && strlen(descStr) > 0) ? SafeStringDup(descStr) : nullptr;

    printf("[AnimationJsonParser] Schema: %s\n", document.schema ? document.schema : "null");
    printf("[AnimationJsonParser] Description: %s\n", document.description ? document.description : "null");

    // 解析animations数组
    printf("[AnimationJsonParser] 开始解析animations数组\n");
    cJSON* animationsArray = cJSON_GetObjectItemCaseSensitive(root, "animations");
    if (cJSON_IsArray(animationsArray)) {
        int arraySize = cJSON_GetArraySize(animationsArray);
        printf("[AnimationJsonParser] 找到animations数组，包含%d个元素\n", arraySize);

        for (int i = 0; i < arraySize; i++) {
            printf("[AnimationJsonParser] 解析第%d个animation配置\n", i + 1);
            cJSON* animationItem = cJSON_GetArrayItem(animationsArray, i);
            if (animationItem != nullptr) {
                AnimationConfig config;
                if (ParseAnimationConfig(animationItem, config)) {
                    document.animations.PushBack(config);
                    printf("[AnimationJsonParser] 第%d个animation配置解析成功\n", i + 1);
                } else {
                    printf("[AnimationJsonParser Error] 第%d个animation配置解析失败\n", i + 1);
                    success = false;
                    break;
                }
            } else {
                printf("[AnimationJsonParser Error] 第%d个animation项为null\n", i + 1);
            }
            printf("[AnimationJsonParser] 第%d个animation配置解析成功2\n", i + 1);
        }
    } else {
        printf("[AnimationJsonParser] 未找到animations数组或格式不正确\n");
    }

    printf("[AnimationJsonParser] 完成解析animations数组\n");

    // 解析animationSets数组
    if (success) {
        printf("[AnimationJsonParser] 开始解析animationSets数组\n");
        cJSON* setsArray = cJSON_GetObjectItemCaseSensitive(root, "animationSets");
        if (cJSON_IsArray(setsArray)) {
            int arraySize = cJSON_GetArraySize(setsArray);
            printf("[AnimationJsonParser] 找到animationSets数组，包含%d个元素\n", arraySize);

            for (int i = 0; i < arraySize; i++) {
                printf("[AnimationJsonParser] 解析第%d个animationSet配置\n", i + 1);
                cJSON* setItem = cJSON_GetArrayItem(setsArray, i);
                if (setItem != nullptr) {
                    AnimationSet animationSet;
                    if (ParseAnimationSet(setItem, animationSet)) {
                        document.animationSets.PushBack(animationSet);
                        printf("[AnimationJsonParser] 第%d个animationSet配置解析成功\n", i + 1);
                    } else {
                        printf("[AnimationJsonParser Error] 第%d个animationSet配置解析失败\n", i + 1);
                        success = false;
                        break;
                    }
                } else {
                    printf("[AnimationJsonParser Error] 第%d个animationSet项为null\n", i + 1);
                }
            }
        } else {
            printf("[AnimationJsonParser] 未找到animationSets数组或格式不正确\n");
        }
    }

    // 解析presets对象
    if (success) {
        printf("[AnimationJsonParser] 开始解析presets对象\n");
        cJSON* presetsObj = cJSON_GetObjectItemCaseSensitive(root, "presets");
        if (cJSON_IsObject(presetsObj)) {
            int presetCount = 0;
            cJSON* presetItem = nullptr;
            cJSON_ArrayForEach(presetItem, presetsObj)
            {
                presetCount++;
                printf("[AnimationJsonParser] 解析第%d个preset: %s\n", presetCount,
                       presetItem->string ? presetItem->string : "unnamed");
                if (presetItem->string != nullptr) {
                    AnimationPreset preset;
                    if (ParseAnimationPreset(presetItem, preset)) {
                        preset.name = SafeStringDup(presetItem->string); // 设置预设名称
                        document.presets.PushBack(preset);               // 使用 List 的 PushBack 方法
                        printf("[AnimationJsonParser] Preset '%s' 解析成功\n", presetItem->string);
                    } else {
                        printf("[AnimationJsonParser Error] Preset '%s' 解析失败\n", presetItem->string);
                        success = false;
                        break;
                    }
                } else {
                    printf("[AnimationJsonParser Error] Preset名称为null\n");
                }
            }
            printf("[AnimationJsonParser] 总共处理了%d个presets\n", presetCount);
        } else {
            printf("[AnimationJsonParser] 未找到presets对象或格式不正确\n");
        }
    }

    cJSON_Delete(root);
    printf("[AnimationJsonParser] JSON解析完成，结果: %s\n", success ? "成功" : "失败");
    return success;
}

bool AnimationJsonParser::ParseFromFile(const char* filePath, AnimationDocument& document)
{
    char* content = ReadFileContent(filePath);
    if (content == nullptr) {
        return false;
    }

    bool result = ParseFromString(content, document);
    free(content);
    return result;
}

bool AnimationJsonParser::ParseAnimationConfig(const cJSON* animationJson, AnimationConfig& config)
{
    if (!cJSON_IsObject(animationJson)) {
        return false;
    }

    // 解析基本信息
    const char* idStr = GetJsonString(animationJson, "name"); // 使用name字段作为id
    config.id = SafeStringDup(idStr);
    const char* typeStr = GetJsonString(animationJson, "type", "property");
    config.type = SafeStringDup(typeStr);

    // 解析target属性（支持嵌套和扁平化两种格式）
    cJSON* targetObj = cJSON_GetObjectItemCaseSensitive(animationJson, "target");
    const char* propertyStr = nullptr;
    float startValue = 0.0f;
    float endValue = 0.0f;

    if (cJSON_IsObject(targetObj)) {
        // 嵌套格式：target.property, target.from, target.to
        propertyStr = GetJsonString(targetObj, "property");
        startValue = static_cast<float>(GetJsonNumber(targetObj, "from", 0.0));
        endValue = static_cast<float>(GetJsonNumber(targetObj, "to", 0.0));
    } else {
        // 扁平化格式：property, from, to
        propertyStr = GetJsonString(animationJson, "property");
        startValue = static_cast<float>(GetJsonNumber(animationJson, "from", 0.0));
        endValue = static_cast<float>(GetJsonNumber(animationJson, "to", 0.0));
    }

    config.target.property = StringToAnimationProperty(propertyStr);
    if (config.target.property == AnimationProperty::UNKNOWN) {
        return false;
    }
    config.target.startValue = startValue;
    config.target.endValue = endValue;

    // 解析timing属性（支持嵌套和扁平化两种格式）
    cJSON* timingObj = cJSON_GetObjectItemCaseSensitive(animationJson, "timing");
    if (cJSON_IsObject(timingObj)) {
        // 嵌套格式：timing.duration, timing.delay
        config.timing.duration = static_cast<uint32_t>(GetJsonInt(timingObj, "duration", 300));
        config.timing.delay = static_cast<uint32_t>(GetJsonInt(timingObj, "delay", 0));
    } else {
        // 扁平化格式：duration, delay
        config.timing.duration = static_cast<uint32_t>(GetJsonInt(animationJson, "duration", 300));
        config.timing.delay = static_cast<uint32_t>(GetJsonInt(animationJson, "delay", 0));
    }

    // 解析repeat属性（支持嵌套和扁平化两种格式）
    cJSON* repeatObj = cJSON_GetObjectItemCaseSensitive(animationJson, "repeat");
    if (cJSON_IsObject(repeatObj)) {
        // 嵌套格式：repeat.count, repeat.mode
        config.timing.repeatCount = GetJsonInt(repeatObj, "count", 1);
        const char* repeatModeStr = GetJsonString(repeatObj, "mode", "none");
        config.timing.repeatMode = StringToRepeatMode(repeatModeStr);
    } else {
        // 扁平化格式：repeatcount, repeatmode
        config.timing.repeatCount = GetJsonInt(animationJson, "repeatcount", 0);
        const char* repeatModeStr = GetJsonString(animationJson, "repeatmode", "none");
        config.timing.repeatMode = StringToRepeatMode(repeatModeStr);
    }

    // 根据repeatcount设置repeat标志
    // repeatCount为0时运行一次不重复，repeatCount>0时需要重复
    // repeatCount=1表示重复一次，即总共运行两次
    config.timing.repeat = (config.timing.repeatCount > 0);

    // 解析easing属性（支持嵌套和扁平化两种格式）
    cJSON* easingObj = cJSON_GetObjectItemCaseSensitive(animationJson, "easing");
    const char* easingTypeStr = nullptr;
    if (cJSON_IsObject(easingObj)) {
        // 嵌套格式：easing.type
        easingTypeStr = GetJsonString(easingObj, "type", "linear");
        config.easing.overshoot = static_cast<float>(GetJsonNumber(easingObj, "overshoot", 1.0));
    } else {
        // 扁平化格式：easingtype
        easingTypeStr = GetJsonString(animationJson, "easingtype", "linear");
        config.easing.overshoot = static_cast<float>(GetJsonNumber(animationJson, "overshoot", 1.0));
    }

    config.easing.type = StringToEasingType(easingTypeStr);

    return true;
}

bool AnimationJsonParser::ParseAnimationSet(const cJSON* setJson, AnimationSet& animationSet)
{
    if (!cJSON_IsObject(setJson)) {
        return false;
    }

    const char* idStr = GetJsonString(setJson, "id");
    animationSet.id = SafeStringDup(idStr);
    const char* typeStr = GetJsonString(setJson, "type", "sequential");
    animationSet.type = SafeStringDup(typeStr);

    // 解析animations数组
    cJSON* animationsArray = cJSON_GetObjectItemCaseSensitive(setJson, "animations");
    if (cJSON_IsArray(animationsArray)) {
        int arraySize = cJSON_GetArraySize(animationsArray);

        for (int i = 0; i < arraySize; i++) {
            cJSON* animationItem = cJSON_GetArrayItem(animationsArray, i);
            if (cJSON_IsString(animationItem)) {
                animationSet.animations.PushBack(SafeStringDup(animationItem->valuestring));
            }
        }
    }

    return true;
}

bool AnimationJsonParser::ParseAnimationPreset(const cJSON* presetJson, AnimationPreset& preset)
{
    if (!cJSON_IsObject(presetJson)) {
        return false;
    }

    // 解析预设名称
    const char* nameStr = GetJsonString(presetJson, "name");
    preset.name = SafeStringDup(nameStr);

    // 解析动画属性
    const char* propertyStr = GetJsonString(presetJson, "property");
    preset.property = StringToAnimationProperty(propertyStr);

    // 解析起始值和结束值
    preset.from = static_cast<float>(GetJsonNumber(presetJson, "from", 0.0));
    preset.to = static_cast<float>(GetJsonNumber(presetJson, "to", 0.0));

    // 解析持续时间
    preset.duration = static_cast<uint32_t>(GetJsonInt(presetJson, "duration", 300));

    // 解析缓动类型
    const char* easingStr = GetJsonString(presetJson, "easingtype", "linear");
    preset.easing = SafeStringDup(easingStr);

    // 解析重复模式
    const char* repeatModeStr = GetJsonString(presetJson, "repeatmode", "none");
    preset.repeatMode = SafeStringDup(repeatModeStr);

    // 解析重复次数
    preset.repeatCount = GetJsonInt(presetJson, "repeatcount", 1);

    return true;
}

const char* AnimationJsonParser::GetJsonString(const cJSON* json, const char* key, const char* defaultValue)
{
    cJSON* item = cJSON_GetObjectItemCaseSensitive(json, key);
    if (cJSON_IsString(item) && item->valuestring != nullptr) {
        return item->valuestring;
    }
    return defaultValue;
}

double AnimationJsonParser::GetJsonNumber(const cJSON* json, const char* key, double defaultValue)
{
    cJSON* item = cJSON_GetObjectItemCaseSensitive(json, key);
    if (cJSON_IsNumber(item)) {
        return item->valuedouble;
    }
    return defaultValue;
}

int AnimationJsonParser::GetJsonInt(const cJSON* json, const char* key, int defaultValue)
{
    cJSON* item = cJSON_GetObjectItemCaseSensitive(json, key);
    if (cJSON_IsNumber(item)) {
        return item->valueint;
    }
    return defaultValue;
}

bool AnimationJsonParser::GetJsonBool(const cJSON* json, const char* key, bool defaultValue)
{
    cJSON* item = cJSON_GetObjectItemCaseSensitive(json, key);
    if (cJSON_IsBool(item)) {
        return cJSON_IsTrue(item);
    }
    return defaultValue;
}

char* AnimationJsonParser::ReadFileContent(const char* filePath)
{
    if (filePath == nullptr) {
        return nullptr;
    }

    FILE* file = fopen(filePath, "r");
    if (file == nullptr) {
        return nullptr;
    }

    // 获取文件大小
    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (fileSize <= 0) {
        fclose(file);
        return nullptr;
    }

    // 分配内存并读取文件内容
    char* buffer = static_cast<char*>(malloc(fileSize + 1));
    if (buffer == nullptr) {
        fclose(file);
        return nullptr;
    }

    size_t bytesRead = fread(buffer, 1, fileSize, file);
    buffer[bytesRead] = '\0';

    fclose(file);
    return buffer;
}

} // namespace OHOS