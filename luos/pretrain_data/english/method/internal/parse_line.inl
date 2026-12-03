namespace Gnik_luos {
    inline bool Pretrain_data::parse_line(const std::string& line, std::string& text) {
        size_t index = 0;
        while (index < line.size() && (line[index] == ' ' || line[index] == '\t' || line[index] == '\r')) {
            index++;
        }
        if (index >= line.size()) {
            return false;
        }
        if (line[index] != '{') {
            throw std::runtime_error("Pretrain_data::load => line is not an object");
        }
        index++;
        bool found = false;
        auto skip_space = [&]() {
            while (index < line.size() && (line[index] == ' ' || line[index] == '\t' || line[index] == '\r')) {
                index++;
            }
        };
        auto parse_string = [&]() {
            if (index >= line.size() || line[index] != '"') {
                throw std::runtime_error("Pretrain_data::load => string is missing");
            }
            index++;
            std::string value;
            while (index < line.size()) {
                char item = line[index];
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
                if (index >= line.size()) {
                    throw std::runtime_error("Pretrain_data::load => string is truncated");
                }
                char escaped = line[index];
                index++;
                if (escaped == 'n') {
                    value.push_back('\n');
                } else if (escaped == 'r') {
                    value.push_back('\r');
                } else if (escaped == 't') {
                    value.push_back('\t');
                } else if (escaped == 'u') {
                    char32_t code = 0;
                    for (int digit = 0; digit < 4; digit++) {
                        if (index >= line.size()) {
                            throw std::runtime_error("Pretrain_data::load => string is truncated");
                        }
                        char hex = line[index];
                        index++;
                        code <<= 4;
                        if (hex >= '0' && hex <= '9') {
                            code |= static_cast<char32_t>(hex - '0');
                        } else if (hex >= 'a' && hex <= 'f') {
                            code |= static_cast<char32_t>(hex - 'a' + 10);
                        } else if (hex >= 'A' && hex <= 'F') {
                            code |= static_cast<char32_t>(hex - 'A' + 10);
                        } else {
                            throw std::runtime_error("Pretrain_data::load => string escape is broken");
                        }
                    }
                    if (code <= 0x7F) {
                        value.push_back(static_cast<char>(code));
                    } else if (code <= 0x7FF) {
                        value.push_back(static_cast<char>(0xC0 | (code >> 6)));
                        value.push_back(static_cast<char>(0x80 | (code & 0x3F)));
                    } else {
                        value.push_back(static_cast<char>(0xE0 | (code >> 12)));
                        value.push_back(static_cast<char>(0x80 | ((code >> 6) & 0x3F)));
                        value.push_back(static_cast<char>(0x80 | (code & 0x3F)));
                    }
                } else {
                    value.push_back(escaped);
                }
            }
            throw std::runtime_error("Pretrain_data::load => string is truncated");
        };
        auto skip_value = [&](auto&& self) -> void {
            skip_space();
            if (index >= line.size()) {
                throw std::runtime_error("Pretrain_data::load => value is missing");
            }
            char item = line[index];
            if (item == '"') {
                parse_string();
                return;
            }
            if (item == '-' || (item >= '0' && item <= '9')) {
                index++;
                while (index < line.size() && ((line[index] >= '0' && line[index] <= '9') || line[index] == '.')) {
                    index++;
                }
                return;
            }
            while (index < line.size() && line[index] >= 'a' && line[index] <= 'z') {
                index++;
            }
        };
        skip_space();
        while (index < line.size() && line[index] != '}') {
            if (line[index] == ',') {
                index++;
                skip_space();
                continue;
            }
            std::string key = parse_string();
            skip_space();
            if (index >= line.size() || line[index] != ':') {
                throw std::runtime_error("Pretrain_data::load => line is broken");
            }
            index++;
            skip_space();
            if (key == "text") {
                text = parse_string();
                found = true;
            } else {
                skip_value(skip_value);
            }
            skip_space();
        }
        if (!found) {
            throw std::runtime_error("Pretrain_data::load => text is missing");
        }
        return true;
    }
}
