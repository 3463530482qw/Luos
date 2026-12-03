namespace Gnik_luos {
    class Embedding {
        public:
            #include "english/available/variable.inl"
        public:
            #include "english/available/function.inl"
        public:
            Embedding();
            ~Embedding();
    };
}
#include "main.inl"
#include "english/method/public/shape.inl"
#include "english/method/public/forward.inl"
#include "english/method/public/backward.inl"
