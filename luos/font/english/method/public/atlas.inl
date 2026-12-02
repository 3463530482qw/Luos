namespace Gnik_luos {
    std::shared_ptr<const Atlas_info> Font::atlas(double pixel_height) const {
        const auto found = atlas_map.find(pixel_height);
        if (found == atlas_map.end()) {
            return nullptr;
        }
        return (*found).second;
    }
}
