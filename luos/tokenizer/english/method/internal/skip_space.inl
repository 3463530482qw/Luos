namespace Gnik_luos {
    inline void Tokenizer::skip_space(const std::string& text, size_t& index) {
        while (index < text.size()) {
            char item = text[index];
            if (item != ' ' && item != '\n' && item != '\r' && item != '\t') {
                return;
            }
            index++;
        }
    }
}
