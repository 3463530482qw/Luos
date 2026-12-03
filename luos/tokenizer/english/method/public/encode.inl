namespace Gnik_luos {
    inline std::vector<int> Tokenizer::encode(const std::string& text) {
        if (token.empty()) {
            throw std::runtime_error("Tokenizer::encode => tokenizer is not loaded");
        }
        std::vector<int> id;
        size_t index = 0;
        while (index < text.size()) {
            size_t found_at = std::string::npos;
            size_t found_len = 0;
            int found_id = 0;
            for (const std::string& item : added) {
                size_t at = text.find(item, index);
                if (at == std::string::npos) {
                    continue;
                }
                if (at < found_at || (at == found_at && item.size() > found_len)) {
                    auto known = id_of.find(item);
                    if (known == id_of.end()) {
                        continue;
                    }
                    found_at = at;
                    found_len = item.size();
                    found_id = (*known).second;
                }
            }
            size_t end = found_at == std::string::npos ? text.size() : found_at;
            if (end > index) {
                std::vector<std::string> piece = split_text(text.substr(index, end - index));
                for (const std::string& item : piece) {
                    std::vector<int> part = encode_piece(item);
                    id.insert(id.end(), part.begin(), part.end());
                }
            }
            if (found_at == std::string::npos) {
                break;
            }
            id.push_back(found_id);
            index = found_at + found_len;
        }
        return id;
    }
}
