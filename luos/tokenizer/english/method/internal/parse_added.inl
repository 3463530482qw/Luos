namespace Gnik_luos {
    inline void Tokenizer::parse_added(const std::string& text) {
        size_t index = text.find("\"added_tokens\":");
        if (index == std::string::npos) {
            throw std::runtime_error("Tokenizer::load => added tokens are missing");
        }
        index = text.find('[', index);
        if (index == std::string::npos) {
            throw std::runtime_error("Tokenizer::load => added tokens are missing");
        }
        index++;
        skip_space(text, index);
        while (index < text.size() && text[index] != ']') {
            if (text[index] == ',') {
                index++;
                skip_space(text, index);
                continue;
            }
            if (text[index] != '{') {
                throw std::runtime_error("Tokenizer::load => added token is broken");
            }
            index++;
            skip_space(text, index);
            std::string content;
            while (index < text.size() && text[index] != '}') {
                if (text[index] == ',') {
                    index++;
                    skip_space(text, index);
                    continue;
                }
                std::string key = parse_string(text, index);
                skip_space(text, index);
                if (index >= text.size() || text[index] != ':') {
                    throw std::runtime_error("Tokenizer::load => added token is broken");
                }
                index++;
                if (key == "content") {
                    skip_space(text, index);
                    content = parse_string(text, index);
                } else {
                    skip_value(text, index);
                }
                skip_space(text, index);
            }
            if (index >= text.size()) {
                throw std::runtime_error("Tokenizer::load => added token is truncated");
            }
            index++;
            if (!content.empty()) {
                added.push_back(content);
            }
            skip_space(text, index);
        }
    }
}
