namespace Gnik_luos {
    inline void Tokenizer::skip_value(const std::string& text, size_t& index) {
        skip_space(text, index);
        if (index >= text.size()) {
            throw std::runtime_error("Tokenizer::load => value is missing");
        }
        char item = text[index];
        if (item == '"') {
            parse_string(text, index);
            return;
        }
        if (item == '{') {
            index++;
            skip_space(text, index);
            while (index < text.size() && text[index] != '}') {
                if (text[index] == ',') {
                    index++;
                    skip_space(text, index);
                    continue;
                }
                parse_string(text, index);
                skip_space(text, index);
                if (index >= text.size() || text[index] != ':') {
                    throw std::runtime_error("Tokenizer::load => object is broken");
                }
                index++;
                skip_value(text, index);
                skip_space(text, index);
            }
            if (index >= text.size()) {
                throw std::runtime_error("Tokenizer::load => object is truncated");
            }
            index++;
            return;
        }
        if (item == '[') {
            index++;
            skip_space(text, index);
            while (index < text.size() && text[index] != ']') {
                if (text[index] == ',') {
                    index++;
                    skip_space(text, index);
                    continue;
                }
                skip_value(text, index);
                skip_space(text, index);
            }
            if (index >= text.size()) {
                throw std::runtime_error("Tokenizer::load => array is truncated");
            }
            index++;
            return;
        }
        if (item == '-' || (item >= '0' && item <= '9')) {
            index++;
            while (index < text.size() && ((text[index] >= '0' && text[index] <= '9') || text[index] == '.')) {
                index++;
            }
            return;
        }
        while (index < text.size() && text[index] >= 'a' && text[index] <= 'z') {
            index++;
        }
    }
}
