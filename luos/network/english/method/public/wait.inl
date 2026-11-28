namespace Gnik_luos {
    inline void Server::wait() {
        if (listener.joinable()) {
            listener.join();
        }
    }
}
