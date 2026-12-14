namespace Gnik_luos {
    Window& Window::run() {
        if (private_route_pending) {
            router();
            private_route_pending = false;
        }
        for (auto& function : private_run) {
            function();
        }
        return *this;
    }
}
