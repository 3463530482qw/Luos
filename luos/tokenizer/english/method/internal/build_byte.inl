namespace Gnik_luos {
    inline void Tokenizer::build_byte() {
        std::vector<int> visible;
        for (int value = 33; value <= 126; value++) {
            visible.push_back(value);
        }
        for (int value = 161; value <= 172; value++) {
            visible.push_back(value);
        }
        for (int value = 174; value <= 255; value++) {
            visible.push_back(value);
        }
        std::vector<int> mapped = visible;
        int extra = 0;
        for (int value = 0; value < 256; value++) {
            bool found = false;
            for (int item : visible) {
                if (item == value) {
                    found = true;
                }
            }
            if (!found) {
                visible.push_back(value);
                mapped.push_back(256 + extra);
                extra++;
            }
        }
        for (size_t index = 0; index < visible.size(); index++) {
            std::string symbol;
            append_code(symbol, static_cast<char32_t>(mapped[index]));
            byte_symbol[static_cast<size_t>(visible[index])] = symbol;
            symbol_byte[static_cast<char32_t>(mapped[index])] = static_cast<unsigned char>(visible[index]);
        }
    }
}
