namespace Gnik_luos {
    inline std::string Tokenizer::parse_string(const std::string& text, size_t& index) {
        if (index >= text.size() || text[index] != '"') {
            throw std::runtime_error("Tokenizer::load => string is missing");
        }
        index++;
        std::string value;
        while (index < text.size()) {
            char item = text[index];
            if (item == '"') {
                index++;
                return value;
            }
            if (item != '\\') {
                value.push_back(item);
                index++;
                continue;
            }
            index++;
            if (index >= text.size()) {
                throw std::runtime_error("Tokenizer::load => string is truncated");
            }
            char escaped = text[index];
            index++;
            if (escaped == 'n') {
                value.push_back('\n');
            } else if (escaped == 'r') {
                value.push_back('\r');
            } else if (escaped == 't') {
                value.push_back('\t');
            } else if (escaped == 'b') {
                value.push_back('\b');
            } else if (escaped == 'f') {
                value.push_back('\f');
            } else if (escaped == 'u') {
                char32_t code = 0;
                for (int digit = 0; digit < 4; digit++) {
                    if (index >= text.size()) {
                        throw std::runtime_error("Tokenizer::load => string is truncated");
                    }
                    char hex = text[index];
                    index++;
                    code <<= 4;
                    if (hex >= '0' && hex <= '9') {
                        code |= static_cast<char32_t>(hex - '0');
                    } else if (hex >= 'a' && hex <= 'f') {
                        code |= static_cast<char32_t>(hex - 'a' + 10);
                    } else if (hex >= 'A' && hex <= 'F') {
                        code |= static_cast<char32_t>(hex - 'A' + 10);
                    } else {
                        throw std::runtime_error("Tokenizer::load => string escape is broken");
                    }
                }
                append_code(value, code);
            } else {
                value.push_back(escaped);
            }
        }
        throw std::runtime_error("Tokenizer::load => string is truncated");
    }
}
