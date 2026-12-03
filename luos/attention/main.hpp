#include "luos/tensor/main.hpp"
namespace Gnik_luos {
    class Attention {
        public:
            #include "english/available/variable.inl"
        public:
            #include "english/available/function.inl"
        public:
            Attention();
            ~Attention();
    };
}
#include "main.inl"
#include "english/method/public/forward.inl"
#include "english/method/public/backward.inl"
