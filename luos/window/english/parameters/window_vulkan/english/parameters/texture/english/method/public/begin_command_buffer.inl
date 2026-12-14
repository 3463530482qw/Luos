namespace Gnik_luos {
    void Vulkan_texture::begin_command_buffer(const std::vector<std::string>& keys) {
        for (const std::string& key : keys) {
            auto it = slot.find(key);
            if (it != slot.end()) {
                it->second.recorded = false;
            }
        }
    }
}
