#include "luos/tokenizer/main.hpp"
namespace Gnik_luos {
    class Pretrain_data {
        public:
            #include "english/available/variable.inl"
        public:
            #include "english/available/function.inl"
        private:
            #include "english/available/internal/variable.inl"
            #include "english/available/internal/function.inl"
        public:
            Pretrain_data();
            ~Pretrain_data();
    };
}
#include "main.inl"
#include "english/method/internal/parse_line.inl"
#include "english/method/internal/fill.inl"
#include "english/method/public/load.inl"
#include "english/method/public/at.inl"
