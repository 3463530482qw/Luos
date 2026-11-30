#include "english/parameters/entry.inl"
namespace Gnik_luos {
    class Json {
        public:
            #include "english/available/function.inl"
            #include "中文/可用/函数.inl"
        private:
            #include "english/available/internal/variable.inl"
        public:
            ~Json();
    };
    using 配置文件 = Json;
}
#include "english/method/public/add.inl"
#include "english/method/public/remove.inl"
#include "english/method/public/clear.inl"
#include "english/method/public/get.inl"
#include "english/method/public/refresh.inl"
#include "main.inl"
