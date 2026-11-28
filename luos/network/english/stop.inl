namespace Gnik_luos {
    inline void Server::stop() {
        if (listener.joinable()) {
            if (server) {
                server->stop();
            }
            listener.join();
        }
        server.reset();
        server_running.store(false);
    }
}
