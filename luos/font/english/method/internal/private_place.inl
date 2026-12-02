namespace Gnik_luos {
    bool Font::private_place(Atlas_info& target, const unsigned char* bitmap, int width, int height, Glyph& metric) {
        const int cell = static_cast<int>(target.pixel_height);
        if (cell <= 0 || bitmap == nullptr || width <= 0 || height <= 0) {
            return false;
        }
        const int slot = cell + atlas_glyph_margin;
        if (target.width == 0) {
            const int bound = private_glyph_bound(private_scale(target.pixel_height)) + atlas_glyph_margin * 2;
            target.width = private_power_of_two(std::max(slot, bound));
            target.height = target.width * atlas_row_budget;
            target.pixels.assign(static_cast<size_t>(target.width) * static_cast<size_t>(target.height) * 4, 0);
        }
        if (slot > target.width) {
            target.need_wider = true;
            return false;
        }
        if (target.cursor_x + slot > target.width) {
            target.cursor_x = 0;
            target.cursor_y += target.row_height;
            target.row_height = 0;
        }
        if (target.cursor_y + cell > target.height) {
            return false;
        }
        const int copy_width = std::min(width, cell);
        const int copy_height = std::min(height, cell);
        const int paste_x = (cell - copy_width) / 2;
        for (int row = 0; row < copy_height; row++) {
            unsigned char* destination = target.pixels.data()
                + (static_cast<size_t>(target.cursor_y + row) * static_cast<size_t>(target.width) + static_cast<size_t>(target.cursor_x + paste_x)) * 4;
            for (int column = 0; column < copy_width; column++) {
                destination[column * 4 + 0] = 255;
                destination[column * 4 + 1] = 255;
                destination[column * 4 + 2] = 255;
                destination[column * 4 + 3] = bitmap[static_cast<size_t>(row) * static_cast<size_t>(width) + static_cast<size_t>(column)];
            }
        }
        metric.width = static_cast<float>(cell);
        metric.height = static_cast<float>(cell);
        metric.u0 = static_cast<float>(target.cursor_x) / static_cast<float>(target.width);
        metric.v0 = static_cast<float>(target.cursor_y) / static_cast<float>(target.height);
        metric.u1 = static_cast<float>(target.cursor_x + cell) / static_cast<float>(target.width);
        metric.v1 = static_cast<float>(target.cursor_y + cell) / static_cast<float>(target.height);
        target.cursor_x += slot;
        target.row_height = std::max(target.row_height, slot);
        target.revision++;
        return true;
    }
}
