namespace Gnik_luos {
    std::array<int, 4> Font::private_pad(int width, int height) {
        int side = 2;
        while (side < width + atlas_glyph_margin * 2 || side < height + atlas_glyph_margin * 2) {
            side *= 2;
        }
        const int left = (side - width) / 2;
        const int top = (side - height) / 2;
        return std::array<int, 4>{left, top, side - width - left, side - height - top};
    }
}
