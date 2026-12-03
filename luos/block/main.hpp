#include "luos/feed_forward/main.hpp"
#include "luos/rms_norm/main.hpp"
#include "luos/attention/main.hpp"
#include "luos/rope/main.hpp"
namespace Gnik_luos {
    class Block {
        public:
            #include "english/available/variable.inl"
        public:
            #include "english/available/function.inl"
        public:
            Block();
            ~Block();
    };
}
#include "main.inl"
#include "english/method/public/shape.inl"
#include "english/method/public/forward.inl"
#include "english/method/public/backward.inl"
