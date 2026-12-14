namespace Gnik_luos {

    bool Vulkan::create_debug_messenger(Vulkan_info& vulkan_info) {
        auto available_layers = context.enumerateInstanceLayerProperties();
        for (const auto& layer : available_layers) {
            if (strcmp(layer.layerName, "VK_LAYER_KHRONOS_validation") == 0) {
                layers.push_back("VK_LAYER_KHRONOS_validation");
                break;
            }
        }
        if (layers.empty()) {
            return false;
        }
        bool has_debug_utils = false;
        for (const auto& extension : context.enumerateInstanceExtensionProperties()) {
            if (strcmp(extension.extensionName, VK_EXT_DEBUG_UTILS_EXTENSION_NAME) == 0) {
                has_debug_utils = true;
                break;
            }
        }
        if (!has_debug_utils) {
            return false;
        }
        bool enabled_extension = false;
        for (const char* extension : vulkan_info.extension) {
            if (strcmp(extension, VK_EXT_DEBUG_UTILS_EXTENSION_NAME) == 0) {
                enabled_extension = true;
                break;
            }
        }
        if (!enabled_extension) {
            vulkan_info.extension.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
        }

        enabled_features = collect_validation_features(vulkan_info.debug_info);
        validation_features.setEnabledValidationFeatures(enabled_features);

        debug_create_info.setMessageSeverity(vulkan_info.debug_info.severity);
        debug_create_info.setMessageType(vulkan_info.debug_info.message_type);
        debug_create_info.setPfnUserCallback(debug_message_callback);
        debug_create_info.setPUserData(nullptr);

        debug_create_info.setPNext(&validation_features);
        return true;
    }

}