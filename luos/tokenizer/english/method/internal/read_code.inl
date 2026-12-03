namespace Gnik_luos {
    inline char32_t Tokenizer::read_code(const std::string& text, size_t& index) {
        if (index >= text.size()) {
            throw std::runtime_error("Tokenizer::read_code => text is truncated");
        }
        unsigned char lead = static_cast<unsigned char>(text[index]);
        size_t need = 1;
        char32_t code = lead;
        if (lead >= 0x80) {
            if ((lead & 0xE0) == 0xC0) {
                need = 2;
                code = lead & 0x1F;
            } else if ((lead & 0xF0) == 0xE0) {
                need = 3;
                code = lead & 0x0F;
            } else if ((lead & 0xF8) == 0xF0) {
                need = 4;
                code = lead & 0x07;
            } else {
                throw std::runtime_error("Tokenizer::read_code => text is not utf-8");
            }
        }
        if (index + need > text.size()) {
            throw std::runtime_error("Tokenizer::read_code => text is truncated");
        }
        for (size_t extra = 1; extra < need; extra++) {
            unsigned char next = static_cast<unsigned char>(text[index + extra]);
            if ((next & 0xC0) != 0x80) {
                throw std::runtime_error("Tokenizer::read_code => text is not utf-8");
            }
            code = (code << 6) | (next & 0x3F);
        }
        index += need;
        return code;
    }
}
