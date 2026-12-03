#include "luos/tensor/main.hpp"
#include "luos/lora/main.hpp"
namespace Gnik_luos {
    class Linear {
        public:
            #include "english/available/variable.inl"
        public:
            #include "english/available/function.inl"
        public:
            Linear();
            ~Linear();
    };
}
#include "main.inl"
#include "english/method/public/shape.inl"
#include "english/method/public/adapt.inl"
#include "english/method/public/merge.inl"
#include "english/method/public/forward.inl"
#include "english/method/public/backward.inl"
