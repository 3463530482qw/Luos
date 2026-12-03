namespace Gnik_luos {
    inline void Pretrain_data::fill(Tokenizer& tokenizer, const std::string& text, size_t max_length) {
        std::vector<int> body = tokenizer.encode(text);
        size_t keep = max_length - 2;
        if (body.size() > keep) {
            body.resize(keep);
        }
        std::vector<int> token;
        token.reserve(max_length);
        token.push_back(tokenizer.bos_id);
        token.insert(token.end(), body.begin(), body.end());
        token.push_back(tokenizer.eos_id);
        while (token.size() < max_length) {
            token.push_back(tokenizer.pad_id);
        }
        std::vector<int> label(token.size(), 0);
        for (size_t index = 0; index < token.size(); index++) {
            if (token[index] == tokenizer.pad_id) {
                label[index] = -100;
            } else {
                label[index] = token[index];
            }
        }
        token_row.push_back(token);
        label_row.push_back(label);
    }
}
