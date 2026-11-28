namespace Gnik_luos {
    class Scene {
        public:
            #include "english/available/variable.inl"
            #include "中文/可用/变量.inl"
        public:
            #include "english/available/function.inl"
            #include "中文/可用/函数.inl"
        private:
            #include "english/available/internal/variable.inl"
        public:
            ~Scene();
    };
    using 场景 = Scene;
}
#include "english/method/public/load.inl"
#include "english/method/public/remove.inl"
#include "english/method/public/clear.inl"
#include "english/method/public/specify.inl"
#include "main.inl"
