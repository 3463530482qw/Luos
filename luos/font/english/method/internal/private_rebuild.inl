namespace Gnik_luos {
    void Font::private_rebuild(std::shared_ptr<Atlas_info>& target) {
        if (target == nullptr) {
            throw std::runtime_error("Font::private_rebuild => No atlas to rebuild");
        }
        Atlas_info& current = *target;
        const bool wider = current.need_wider;
        const std::vector<char32_t> order = current.glyph_order;
        const int width = wider ? current.width * 2 : current.width;
        const int height = current.height * 2;
        if (static_cast<int64_t>(width) * static_cast<int64_t>(height) > static_cast<int64_t>(atlas_pixel_limit)) {
            throw std::runtime_error("Font::private_rebuild => Font atlas is too large: " + name);
        }
        std::shared_ptr<Atlas_info> grown = std::make_shared<Atlas_info>();
        Atlas_info& next = *grown;
        next.pixel_height = current.pixel_height;
        next.width = width;
        next.height = height;
        next.pixels.assign(static_cast<size_t>(width) * static_cast<size_t>(height) * 4, 0);
        const double scale = private_scale(next.pixel_height);
        for (char32_t codepoint : order) {
            int advance = 0;
            int bearing = 0;
            stbtt_GetCodepointHMetrics(&font_info, static_cast<int>(codepoint), &advance, &bearing);
            const Glyph baked = private_bake(grown, codepoint, scale, static_cast<float>(static_cast<double>(advance) * scale));
            (*grown).glyph_order.push_back(codepoint);
            (*grown).glyph.emplace(codepoint, baked);
        }
        target = grown;
    }
}
