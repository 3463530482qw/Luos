namespace Gnik_luos {
    inline void Tokenizer::load(const std::string& path) {
        std::ifstream input(path, std::ios::binary);
        if (!input) {
            throw std::runtime_error("Tokenizer::load => file is missing");
        }
        input.seekg(0, std::ios::end);
        std::streamsize size = input.tellg();
        if (size < 0) {
            throw std::runtime_error("Tokenizer::load => file is missing");
        }
        std::string text(static_cast<size_t>(size), '\0');
        input.seekg(0);
        input.read(text.data(), size);
        token.clear();
        id_of.clear();
        rank.clear();
        added.clear();
        parse_added(text);
        parse_vocab(text);
        parse_merge(text);
        for (size_t left = 1; left < added.size(); left++) {
            std::string item = added[left];
            size_t right = left;
            while (right > 0 && added[right - 1].size() < item.size()) {
                added[right] = added[right - 1];
                right--;
            }
            added[right] = item;
        }
        auto require = [&](const char* name, int& slot) {
            auto found = id_of.find(name);
            if (found == id_of.end()) {
                throw std::runtime_error("Tokenizer::load => special token is missing");
            }
            slot = (*found).second;
        };
        require("<|im_start|>", bos_id);
        require("<|im_end|>", eos_id);
        require("<|endoftext|>", pad_id);
        if (vocab_count == 0) {
            throw std::runtime_error("Tokenizer::load => vocab is missing");
        }
    }
}
