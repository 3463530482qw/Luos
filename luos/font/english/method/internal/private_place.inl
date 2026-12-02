namespace Gnik_luos {
    bool Font::private_place(Atlas_info& target, const unsigned char* bitmap, int width, int height, Glyph& metric) {
        const std::array<int, 4> pad = private_pad(width, height);
        const int side = width + pad[0] + pad[2];
        if (target.width == 0) {
            const int bound = private_glyph_bound(private_scale(target.pixel_height)) + atlas_glyph_margin * 2;
            target.width = private_power_of_two(std::max(side, bound));
            target.height = target.width * atlas_row_budget;
            target.pixels.assign(static_cast<size_t>(target.width) * static_cast<size_t>(target.height) * 4, 0);
        }
        if (side > target.width) {
            target.need_wider = true;
            return false;
        }
        if (target.cursor_x + side > target.width) {
            target.cursor_x = 0;
            target.cursor_y += target.row_height;
            target.row_height = 0;
        }
        if (target.cursor_y + side > target.height) {
            return false;
        }
        for (int row = 0; row < height; row++) {
            unsigned char* destination = target.pixels.data()
                + (static_cast<size_t>(target.cursor_y + pad[1] + row) * static_cast<size_t>(target.width) + static_cast<size_t>(target.cursor_x + pad[0])) * 4;
            for (int column = 0; column < width; column++) {
                destination[column * 4 + 0] = 255;
                destination[column * 4 + 1] = 255;
                destination[column * 4 + 2] = 255;
                destination[column * 4 + 3] = bitmap[static_cast<size_t>(row) * static_cast<size_t>(width) + static_cast<size_t>(column)];
            }
        }
        metric.width = static_cast<float>(width);
        metric.height = static_cast<float>(height);
        const float inset_u = 0.5f / static_cast<float>(target.width);
        const float inset_v = 0.5f / static_cast<float>(target.height);
        metric.u0 = (static_cast<float>(target.cursor_x + pad[0]) / static_cast<float>(target.width)) + inset_u;
        metric.v0 = (static_cast<float>(target.cursor_y + pad[1]) / static_cast<float>(target.height)) + inset_v;
        metric.u1 = (static_cast<float>(target.cursor_x + pad[0] + width) / static_cast<float>(target.width)) - inset_u;
        metric.v1 = (static_cast<float>(target.cursor_y + pad[1] + height) / static_cast<float>(target.height)) - inset_v;
        target.cursor_x += side;
        target.row_height = std::max(target.row_height, side);
        target.revision++;
        return true;
    }
}
