namespace Gnik_luos {
    void Text::warm() {   // 只烤字形、不进顶点:整帧的文字先一起烤完,排版时图集就不会再重建
        if (face == nullptr || content.empty() || font_size <= 0.0f) {
            return;
        }
        const double pixel_height = static_cast<double>(font_size);
        for (char32_t codepoint : utf8_decode(content)) {
            face->glyph(codepoint, pixel_height);
        }
    }
}
