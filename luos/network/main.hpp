#include "english/parameters/server_handler.inl"
#include "english/parameters/server_config.inl"
namespace Gnik_luos {
    class Server {
        public:
            #include "english/available/variable.inl"
            #include "中文/可用/变量.inl"
        public:
            #include "english/available/function.inl"
            #include "中文/可用/函数.inl"
        private:
            #include "english/available/internal/variable.inl"
        private:
            #include "english/available/internal/function.inl"
        public:
            Server();
            ~Server();
    };
    using 服务器 = Server;
}
#include "english/method/public/load.inl"
#include "english/method/public/get.inl"
#include "english/method/public/post.inl"
#include "english/method/public/start.inl"
#include "english/method/public/stop.inl"
#include "english/method/public/wait.inl"
#include "english/method/public/running.inl"
#include "english/method/internal/private_validate.inl"
#include "english/method/internal/private_apply.inl"
#include "main.inl"
