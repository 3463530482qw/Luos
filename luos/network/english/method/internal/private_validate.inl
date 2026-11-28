namespace Gnik_luos {
    inline void Server::private_validate() const {
        if (config.certificate_path.empty()) {
            throw std::runtime_error("Server::start => certificate_path is empty");
        }
        if (config.private_key_path.empty()) {
            throw std::runtime_error("Server::start => private_key_path is empty");
        }
        if (config.port < 0 || config.port > 65535) {
            throw std::runtime_error("Server::start => port is out of range");
        }
        if (config.thread_quantity == 0) {
            throw std::runtime_error("Server::start => thread_quantity is zero");
        }
        if (config.payload_max_length == 0) {
            throw std::runtime_error("Server::start => payload_max_length is zero");
        }
        if (config.read_timeout < 0) {
            throw std::runtime_error("Server::start => read_timeout is negative");
        }
        if (config.write_timeout < 0) {
            throw std::runtime_error("Server::start => write_timeout is negative");
        }
    }
}
