namespace Gnik_luos {
    Glyph Font::glyph(char32_t codepoint, double pixel_height) {
        if (!ready) {
            throw std::runtime_error("Font::glyph => No font loaded");
        }
        const int side = texture_side(pixel_height);
        if (side <= 0) {
            return Glyph{};
        }
        const double key = static_cast<double>(side);
        if (stbtt_FindGlyphIndex(&font_info, static_cast<int>(codepoint)) == 0) {
            return Glyph{};
        }
        const double scale = private_scale(key);
        int advance = 0;
        int bearing = 0;
        stbtt_GetCodepointHMetrics(&font_info, static_cast<int>(codepoint), &advance, &bearing);
        Glyph blank{};
        blank.advance = static_cast<float>(static_cast<double>(advance) * scale);
        if (codepoint < 32) {
            return blank;
        }
        const auto found = atlas_map.find(key);
        std::shared_ptr<Atlas_info> target{};
        if (found == atlas_map.end()) {
            if (atlas_map.size() >= font_size_limit) {
                throw std::runtime_error("Font::glyph => Too many sizes on one font: " + name);
            }
            target = std::make_shared<Atlas_info>();
            (*target).pixel_height = key;
            atlas_map[key] = target;
        } else {
            target = (*found).second;
        }
        std::shared_ptr<Atlas_info> locked_atlas = target;
        std::lock_guard<std::mutex> lock((*locked_atlas).guard);
        const auto cached = (*target).glyph.find(codepoint);
        if (cached != (*target).glyph.end()) {
            return (*cached).second;
        }
        Glyph baked = private_bake(target, codepoint, scale, blank.advance);
        atlas_map[key] = target;
        if (baked.width <= 0.0f || baked.height <= 0.0f) {
            return blank;
        }
        (*target).glyph_order.push_back(codepoint);
        (*target).glyph.emplace(codepoint, baked);
        return baked;
    }
}
