namespace Gnik_luos {
    struct Database_config {
        std::string path{"data/apps.db"};
        int busy_timeout_millisecond{5000};
        bool write_ahead_log{true};
        bool full_synchronous{true};
    };
    using 数据库配置 = Database_config;
}
