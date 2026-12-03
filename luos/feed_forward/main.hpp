#include "luos/linear/main.hpp"
namespace Gnik_luos {
    class Feed_forward {
        public:
            #include "english/available/variable.inl"
        public:
            #include "english/available/function.inl"
        public:
            Feed_forward();
            ~Feed_forward();
    };
}
#include "main.inl"
#include "english/method/public/shape.inl"
#include "english/method/public/forward.inl"
#include "english/method/public/backward.inl"
