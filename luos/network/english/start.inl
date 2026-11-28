namespace Gnik_luos {
    inline void Server::start() {
        if (server_running.load()) {
            throw std::runtime_error("Server::start => The server is already running");
        }
        private_validate();
        auto instance = std::make_unique<httplib::SSLServer>(
            config.certificate_path.c_str(),
            config.private_key_path.c_str(),
            nullptr,
            nullptr,
            config.private_key_password.empty() ? nullptr : config.private_key_password.c_str());
        if (!instance->is_valid()) {
            throw std::runtime_error("Server::start => Invalid certificate or private key");
        }
        server = std::move(instance);
        private_apply();
        if (!server->bind_to_port(config.bind_address, config.port)) {
            server.reset();
            throw std::runtime_error("Server::start => Failed to bind " + config.bind_address + ":" + std::to_string(config.port));
        }
        server_running.store(true);
        listener = std::jthread([this]() {
            server->listen_after_bind();
            server_running.store(false);
        });
    }
}
