namespace Gnik_luos {
    bool Font::size_available(double pixel_height) const {
        if (atlas(pixel_height) != nullptr) {
            return true;
        }
        return atlas_map.size() < font_size_limit;
    }
}
