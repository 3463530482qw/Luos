namespace Gnik_luos {
    inline void Pretrain_data::load(const std::string& path, Tokenizer& tokenizer, size_t max_length) {
        if (max_length < 2) {
            throw std::runtime_error("Pretrain_data::load => length is too short");
        }
        std::ifstream input(path, std::ios::binary);
        if (!input) {
            throw std::runtime_error("Pretrain_data::load => file is missing");
        }
        token_row.clear();
        label_row.clear();
        std::string line;
        while (std::getline(input, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            std::string text;
            if (!parse_line(line, text)) {
                continue;
            }
            fill(tokenizer, text, max_length);
        }
        count = token_row.size();
    }
}
