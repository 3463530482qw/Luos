namespace Gnik_luos {
    inline void Server::private_apply() {
        server->set_payload_max_length(config.payload_max_length);
        server->set_read_timeout(config.read_timeout);
        server->set_write_timeout(config.write_timeout);
        server->new_task_queue = [quantity = config.thread_quantity]() {
            return new httplib::ThreadPool(quantity);
        };
        for (const auto& route : get_routes) {
            server->Get(route.first, route.second);
        }
        for (const auto& route : post_routes) {
            server->Post(route.first, route.second);
        }
    }
}
