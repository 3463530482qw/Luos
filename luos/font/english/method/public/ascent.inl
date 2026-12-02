namespace Gnik_luos {
    double Font::ascent(double pixel_height) const {
        if (!ready || pixel_height <= 0.0) {
            return 0.0;
        }
        return static_cast<double>(ascent_metric) * private_scale(pixel_height);
    }
}
