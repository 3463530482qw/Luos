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
#include "english/load.inl"
#include "english/get.inl"
#include "english/post.inl"
#include "english/start.inl"
#include "english/stop.inl"
#include "english/wait.inl"
#include "english/running.inl"
#include "english/method/internal/private_validate.inl"
#include "english/method/internal/private_apply.inl"
#include "main.inl"
