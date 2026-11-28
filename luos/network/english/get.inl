namespace Gnik_luos {
    inline Server& Server::get(std::string_view path, Server_handler handler) {
        if (server_running.load()) {
            throw std::runtime_error("Server::get => The server is running");
        }
        if (path.empty()) {
            throw std::runtime_error("Server::get => path is empty");
        }
        if (!handler) {
            throw std::runtime_error("Server::get => handler is empty");
        }
        get_routes.emplace_back(std::string(path), std::move(handler));
        return *this;
    }
}
