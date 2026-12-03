namespace Gnik_luos {
    inline std::vector<int> Tokenizer::encode_piece(const std::string& text) {
        std::vector<std::string> symbol;
        symbol.reserve(text.size());
        for (char item : text) {
            symbol.push_back(byte_symbol[static_cast<unsigned char>(item)]);
        }
        symbol = merge_symbol(symbol);
        std::vector<int> id;
        id.reserve(symbol.size());
        for (const std::string& item : symbol) {
            auto found = id_of.find(item);
            if (found == id_of.end()) {
                throw std::runtime_error("Tokenizer::encode => token is missing");
            }
            id.push_back((*found).second);
        }
        return id;
    }
}
