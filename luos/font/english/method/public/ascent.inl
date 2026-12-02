namespace Gnik_luos {
    double Font::ascent(double pixel_height) const {
        const int side = texture_side(pixel_height);
        if (!ready || side <= 0) {
            return 0.0;
        }
        return static_cast<double>(ascent_metric) * private_scale(static_cast<double>(side));
    }
}
