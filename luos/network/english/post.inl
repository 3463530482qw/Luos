namespace Gnik_luos {
    inline Server& Server::post(std::string_view path, Server_handler handler) {
        if (server_running.load()) {
            throw std::runtime_error("Server::post => The server is running");
        }
        if (path.empty()) {
            throw std::runtime_error("Server::post => path is empty");
        }
        if (!handler) {
            throw std::runtime_error("Server::post => handler is empty");
        }
        post_routes.emplace_back(std::string(path), std::move(handler));
        return *this;
    }
}
