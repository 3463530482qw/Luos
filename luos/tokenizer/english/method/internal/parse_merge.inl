namespace Gnik_luos {
    inline void Tokenizer::parse_merge(const std::string& text) {
        size_t index = text.find("\"merges\":");
        if (index == std::string::npos) {
            throw std::runtime_error("Tokenizer::load => merges are missing");
        }
        index = text.find('[', index);
        if (index == std::string::npos) {
            throw std::runtime_error("Tokenizer::load => merges are missing");
        }
        index++;
        skip_space(text, index);
        int order = 0;
        while (index < text.size() && text[index] != ']') {
            if (text[index] == ',') {
                index++;
                skip_space(text, index);
                continue;
            }
            if (text[index] != '[') {
                throw std::runtime_error("Tokenizer::load => merge is broken");
            }
            index++;
            skip_space(text, index);
            std::string left = parse_string(text, index);
            skip_space(text, index);
            if (index >= text.size() || text[index] != ',') {
                throw std::runtime_error("Tokenizer::load => merge is broken");
            }
            index++;
            skip_space(text, index);
            std::string right = parse_string(text, index);
            skip_space(text, index);
            if (index >= text.size() || text[index] != ']') {
                throw std::runtime_error("Tokenizer::load => merge is broken");
            }
            index++;
            rank[{left, right}] = order;
            order++;
            skip_space(text, index);
        }
    }
}
