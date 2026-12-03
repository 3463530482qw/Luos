namespace Gnik_luos {
    inline void Tokenizer::parse_vocab(const std::string& text) {
        size_t index = text.find("\"vocab\":");
        if (index == std::string::npos) {
            throw std::runtime_error("Tokenizer::load => vocab is missing");
        }
        index = text.find('{', index);
        if (index == std::string::npos) {
            throw std::runtime_error("Tokenizer::load => vocab is missing");
        }
        index++;
        skip_space(text, index);
        while (index < text.size() && text[index] != '}') {
            if (text[index] == ',') {
                index++;
                skip_space(text, index);
                continue;
            }
            std::string key = parse_string(text, index);
            skip_space(text, index);
            if (index >= text.size() || text[index] != ':') {
                throw std::runtime_error("Tokenizer::load => vocab is broken");
            }
            index++;
            skip_space(text, index);
            if (index >= text.size() || text[index] < '0' || text[index] > '9') {
                throw std::runtime_error("Tokenizer::load => vocab id is broken");
            }
            int value = 0;
            while (index < text.size() && text[index] >= '0' && text[index] <= '9') {
                value = value * 10 + (text[index] - '0');
                index++;
            }
            if (static_cast<size_t>(value) >= token.size()) {
                token.resize(static_cast<size_t>(value) + 1);
            }
            token[static_cast<size_t>(value)] = key;
            id_of[key] = value;
            skip_space(text, index);
        }
        vocab_count = static_cast<int>(token.size());
    }
}
