namespace Gnik_luos {
    inline bool Tokenizer::span_has(const std::vector<std::pair<char32_t, char32_t>>& span, char32_t code) {
        size_t low = 0;
        size_t high = span.size();
        while (low < high) {
            size_t mid = (low + high) / 2;
            if (code < span[mid].first) {
                high = mid;
            } else if (code > span[mid].second) {
                low = mid + 1;
            } else {
                return true;
            }
        }
        return false;
    }
}
