namespace Gnik_luos {
    std::shared_ptr<const Atlas_info> Font::atlas(double pixel_height) const {
        const int side = texture_side(pixel_height);
        if (side <= 0) {
            return nullptr;
        }
        const auto found = atlas_map.find(static_cast<double>(side));
        if (found == atlas_map.end()) {
            return nullptr;
        }
        return (*found).second;
    }
}
