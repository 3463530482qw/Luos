namespace Gnik_luos {
    Information_image Font::default_image(int side) {
        if (side < 1) {
            side = 1;
        }
        if (side > font_default_texture_limit) {
            side = font_default_texture_limit;
        }
        const int thickness = std::max(2, side / 16);
        std::vector<unsigned char> pixels(static_cast<size_t>(side) * side * 4, 0);
        const auto fill = [&pixels, side](int x0, int y0, int x1, int y1, unsigned char red, unsigned char green, unsigned char blue) {
            for (int y = std::max(0, y0); y < std::min(side, y1); y++) {
                for (int x = std::max(0, x0); x < std::min(side, x1); x++) {
                    unsigned char* texel = &pixels[(static_cast<size_t>(y) * side + static_cast<size_t>(x)) * 4];
                    texel[0] = red;
                    texel[1] = green;
                    texel[2] = blue;
                    texel[3] = 255;
                }
            }
        };
        for (size_t index = 3; index < pixels.size(); index += 4) {
            pixels[index] = 255;
        }
        fill(0, 0, side, side, 110, 118, 132);
        fill(0, 0, side, thickness, 226, 232, 240);
        fill(0, side - thickness, side, side, 226, 232, 240);
        fill(0, 0, thickness, side, 226, 232, 240);
        fill(side - thickness, 0, side, side, 226, 232, 240);
        fill(side / 5, side / 4, side - side / 5, side / 4 + thickness, 240, 244, 250);
        fill(side / 5, side / 2 - thickness / 2, side - side / 4, side / 2 + thickness / 2, 240, 244, 250);
        fill(side / 4, side * 3 / 4 - thickness, side - side / 5, side * 3 / 4, 240, 244, 250);
        Information_image image{};
        image.pixels = std::move(pixels);
        image.data = image.pixels.data();
        image.identity = next_texture_identity();
        image.width = side;
        image.height = side;
        image.channels = 4;
        return image;
    }
}
