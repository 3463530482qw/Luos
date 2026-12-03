namespace Gnik_luos {
    inline std::vector<std::string> Tokenizer::merge_symbol(std::vector<std::string> symbol) {
        if (symbol.size() < 2) {
            return symbol;
        }
        std::vector<int> next(symbol.size());
        for (size_t index = 0; index < symbol.size(); index++) {
            next[index] = static_cast<int>(index) + 1;
        }
        next.back() = -1;
        while (true) {
            int best_rank = -1;
            int best_left = -1;
            for (int index = 0; index >= 0; index = next[static_cast<size_t>(index)]) {
                int right = next[static_cast<size_t>(index)];
                if (right < 0) {
                    break;
                }
                auto found = rank.find({symbol[static_cast<size_t>(index)], symbol[static_cast<size_t>(right)]});
                if (found == rank.end()) {
                    continue;
                }
                int value = (*found).second;
                if (best_rank < 0 || value < best_rank) {
                    best_rank = value;
                    best_left = index;
                }
            }
            if (best_left < 0) {
                break;
            }
            int right = next[static_cast<size_t>(best_left)];
            symbol[static_cast<size_t>(best_left)] += symbol[static_cast<size_t>(right)];
            next[static_cast<size_t>(best_left)] = next[static_cast<size_t>(right)];
        }
        std::vector<std::string> merged;
        for (int index = 0; index >= 0; index = next[static_cast<size_t>(index)]) {
            merged.push_back(symbol[static_cast<size_t>(index)]);
        }
        return merged;
    }
}
