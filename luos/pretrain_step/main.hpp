#include "luos/tie/main.hpp"
#include "luos/feed_forward/main.hpp"
#include "luos/rms_norm/main.hpp"
#include "luos/attention/main.hpp"
#include "luos/rope/main.hpp"
#include "luos/block/main.hpp"
#include "luos/cross_entropy/main.hpp"
#include "luos/adamw/main.hpp"
#include "luos/schedule/main.hpp"
namespace Gnik_luos {
    class Pretrain_step {
        public:
            #include "english/available/variable.inl"
        public:
            #include "english/available/function.inl"
        public:
            Pretrain_step();
            ~Pretrain_step();
    };
}
#include "main.inl"
#include "english/method/public/shape.inl"
#include "english/method/public/adapt.inl"
#include "english/method/public/run.inl"
