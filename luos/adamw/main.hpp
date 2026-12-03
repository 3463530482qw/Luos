namespace Gnik_luos {
    class Adamw {
        public:
            #include "english/available/variable.inl"
        public:
            #include "english/available/function.inl"
        public:
            Adamw();
            ~Adamw();
    };
}
#include "main.inl"
#include "english/method/public/add.inl"
#include "english/method/public/clip_grad.inl"
#include "english/method/public/step.inl"
