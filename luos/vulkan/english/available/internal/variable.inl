vk::raii::Context context;
std::vector<const char*> layers;
std::vector<vk::ValidationFeatureEnableEXT> enabled_features;
vk::ValidationFeaturesEXT validation_features;
vk::DebugUtilsMessengerCreateInfoEXT debug_create_info;
vk::raii::DebugUtilsMessengerEXT debug_messenger{nullptr};