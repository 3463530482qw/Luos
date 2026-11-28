namespace Gnik_luos {
    class Run {
        public:
            #include "english/available/function.inl"
            #include "中文/可用/函数.inl"
        private:
            #include "english/available/internal/variable.inl"
        private:
            #include "english/available/internal/function.inl"
        public:
            Run();
    };
    using 运行 = Run;
}
#include "english/method/public/scene.inl"
#include "english/method/public/thread.inl"
#include "english/method/public/start.inl"
#include "english/method/public/window.inl"
#include "english/method/internal/router.inl"
#include "main.inl"
