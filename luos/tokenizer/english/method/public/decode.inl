namespace Gnik_luos {
    inline std::string Tokenizer::decode(const std::vector<int>& id) {
        if (token.empty()) {
            throw std::runtime_error("Tokenizer::decode => tokenizer is not loaded");
        }
        std::string raw;
        for (int item : id) {
            if (item < 0 || static_cast<size_t>(item) >= token.size() || token[static_cast<size_t>(item)].empty()) {
                throw std::runtime_error("Tokenizer::decode => token is missing");
            }
            raw += token[static_cast<size_t>(item)];
        }
        std::string bytes;
        size_t index = 0;
        while (index < raw.size()) {
            char32_t code = read_code(raw, index);
            auto found = symbol_byte.find(code);
            if (found == symbol_byte.end()) {
                throw std::runtime_error("Tokenizer::decode => symbol is missing");
            }
            bytes.push_back(static_cast<char>((*found).second));
        }
        return bytes;
    }
}
