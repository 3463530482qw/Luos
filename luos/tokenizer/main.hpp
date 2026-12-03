namespace Gnik_luos {
    class Tokenizer {
        public:
            #include "english/available/variable.inl"
        public:
            #include "english/available/function.inl"
        private:
            #include "english/available/internal/variable.inl"
            #include "english/available/internal/function.inl"
        public:
            Tokenizer();
            ~Tokenizer();
    };
}
#include "main.inl"
#include "english/method/internal/append_code.inl"
#include "english/method/internal/read_code.inl"
#include "english/method/internal/build_byte.inl"
#include "english/method/internal/build_span.inl"
#include "english/method/internal/span_has.inl"
#include "english/method/internal/letter.inl"
#include "english/method/internal/number.inl"
#include "english/method/internal/gap.inl"
#include "english/method/internal/skip_space.inl"
#include "english/method/internal/parse_string.inl"
#include "english/method/internal/skip_value.inl"
#include "english/method/internal/parse_added.inl"
#include "english/method/internal/parse_vocab.inl"
#include "english/method/internal/parse_merge.inl"
#include "english/method/internal/split_text.inl"
#include "english/method/internal/merge_symbol.inl"
#include "english/method/internal/encode_piece.inl"
#include "english/method/public/load.inl"
#include "english/method/public/encode.inl"
#include "english/method/public/decode.inl"
