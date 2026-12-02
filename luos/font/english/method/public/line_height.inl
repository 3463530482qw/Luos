namespace Gnik_luos {
    double Font::line_height(double pixel_height) const {
        if (!ready || pixel_height <= 0.0) {
            return 0.0;
        }
        const double scale = private_scale(pixel_height);
        return static_cast<double>(ascent_metric - descent_metric + line_gap_metric) * scale;
    }
}
