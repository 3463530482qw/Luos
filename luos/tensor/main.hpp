#include "english/parameters/tensor/main.hpp"
namespace Gnik_luos {
    class Tensor_x {
        public:
            #include "english/available/variable.inl"
        public:
            #include "english/available/function.inl"
        public:
            Tensor_x();
            ~Tensor_x();
    };
}
#include "main.inl"
#include "english/method/public/add.inl"
#include "english/method/public/add_backward.inl"
#include "english/method/public/matmul.inl"
#include "english/method/public/matmul_backward.inl"
