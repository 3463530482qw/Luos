namespace Gnik_luos {
    inline bool Tokenizer::letter(char32_t code) {
        return span_has(letter_span, code);
    }
}
