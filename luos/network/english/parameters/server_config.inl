namespace Gnik_luos {
    struct Server_config {
        std::string bind_address{"127.0.0.1"};
        int port{8443};
        std::string certificate_path;
        std::string private_key_path;
        std::string private_key_password;
        size_t thread_quantity{4};
        size_t payload_max_length{8 * 1024 * 1024};
        time_t read_timeout{5};
        time_t write_timeout{5};
    };
    using 服务器配置 = Server_config;
}
