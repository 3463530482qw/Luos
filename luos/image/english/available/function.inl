Image& load(const char* path);
Image& batch_load(const simdjson::dom::element& json, std::string_view type);
Information_image& find(const std::string& path);
Image& forget(const std::string& path);
Image& save(const std::string& path, const unsigned char* pixels, uint32_t width, uint32_t height);
Image& clear();
