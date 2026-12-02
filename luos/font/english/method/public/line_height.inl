namespace Gnik_luos {
    double Font::line_height(double pixel_height) const {
        const int side = texture_side(pixel_height);
        if (!ready || side <= 0) {
            return 0.0;
        }
        const double scale = private_scale(static_cast<double>(side));
        return static_cast<double>(ascent_metric - descent_metric + line_gap_metric) * scale;
    }
}
