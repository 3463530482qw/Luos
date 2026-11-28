namespace Gnik_luos {
    inline bool Server::running() const {
        return server_running.load();
    }
}
