#include "english/parameters/phase.inl"
namespace Gnik_luos {
    class Thread {
        public:
            #include "english/available/function.inl"
            #include "中文/可用/函数.inl"
        private:
            #include "english/available/internal/variable.inl"
        private:
            #include "english/available/internal/function.inl"
        public:
            Thread();
            ~Thread();
    };
    using 线程 = Thread;
}
#include "english/method/public/pack.inl"
#include "english/method/internal/dispatch.inl"
#include "english/method/internal/generation.inl"
#include "english/method/public/run.inl"
#include "english/method/public/clear.inl"
#include "english/method/internal/wait.inl"
#include "main.inl"
