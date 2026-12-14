namespace Gnik_luos {
    void Vulkan_texture::finish_frame(const std::vector<std::string>& keys) {
        for (const std::string& key : keys) {
            auto it = slot.find(key);
            if (it != slot.end()) {
                it->second.pending = false;
                it->second.recorded = false;
            }
        }
    }
}
