namespace Gnik_luos {
    struct Atlas_info {
        std::vector<unsigned char> pixels{};
        int width{0};
        int height{0};
        int cursor_x{0};
        int cursor_y{0};
        int row_height{0};
        bool need_wider{false};
        double pixel_height{0.0};
        std::vector<char32_t> glyph_order{};
        std::map<char32_t, Glyph> glyph{};
        uint64_t revision{0};
        std::mutex guard{};
    };
}
