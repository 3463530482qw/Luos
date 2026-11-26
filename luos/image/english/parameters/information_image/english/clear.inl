namespace Gnik_luos {
    void Information_image::clear() {
        if (pixels.empty() && data != nullptr) {
            stbi_image_free(data);   // 外部交给图片模块的像素:由模块统一放掉
        }
        pixels.clear();
        data = nullptr;
        identity = 0;
        width = 0;
        height = 0;
    }
}
