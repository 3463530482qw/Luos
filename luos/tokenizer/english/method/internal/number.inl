namespace Gnik_luos {
    inline bool Tokenizer::number(char32_t code) {
        return span_has(number_span, code);
    }
}
