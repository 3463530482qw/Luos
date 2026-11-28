namespace Gnik_luos {
    using Server_handler = std::function<void(const httplib::Request&, httplib::Response&)>;
    using 服务器处理函数 = Server_handler;
}
