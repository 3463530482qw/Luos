namespace Gnik_luos {
    Glyph Font::private_bake(std::shared_ptr<Atlas_info>& target, char32_t codepoint, double scale, float advance) {
        int width = 0;
        int height = 0;
        int offset_x = 0;
        int offset_y = 0;
        unsigned char* bitmap = stbtt_GetCodepointBitmap(
            &font_info,
            static_cast<float>(scale),
            static_cast<float>(scale),
            static_cast<int>(codepoint),
            &width,
            &height,
            &offset_x,
            &offset_y
        );
        Glyph metric{};
        metric.advance = advance;
        if (bitmap == nullptr || width <= 0 || height <= 0) {
            stbtt_FreeBitmap(bitmap, nullptr);
            return metric;
        }
        for (int attempt = 0; attempt < 2; attempt++) {
            if (private_place(*target, bitmap, width, height, metric)) {
                stbtt_FreeBitmap(bitmap, nullptr);
                const int cell = static_cast<int>((*target).pixel_height);
                const int shown = width < cell ? width : cell;
                const int paste_x = (cell - shown) / 2;
                metric.offset_x = (static_cast<float>(cell - width) * 0.5f) - static_cast<float>(paste_x);
                metric.offset_y = static_cast<float>(-offset_y);
                return metric;
            }
            if (attempt == 0) {
                private_rebuild(target);
            }
        }
        stbtt_FreeBitmap(bitmap, nullptr);
        throw std::runtime_error("Font::private_bake => Glyph does not fit any atlas: " + name);
    }
}
