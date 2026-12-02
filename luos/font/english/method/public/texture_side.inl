namespace Gnik_luos {
    int Font::texture_side(double pixel_height) {
        if (pixel_height <= 0.0) {
            return 0;
        }
        return static_cast<int>(std::lround(pixel_height));
    }
}
