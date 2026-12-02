namespace Gnik_luos {
    void Information_image::clear() {
        if (pixels.empty() && data != nullptr) {
            stbi_image_free(data);
        }
        pixels.clear();
        data = nullptr;
        identity = 0;
        width = 0;
        height = 0;
    }
}
