namespace Gnik_luos {
    inline Database& Database::open(std::string_view path) {
        std::scoped_lock lock(guard);
        if (path.empty()) {
            throw std::runtime_error("Database::open => path is empty");
        }
        close();
        const std::string file(path);
        const std::filesystem::path target = std::filesystem::path(private_wide_path(file));
        if (target.has_parent_path()) {
            std::error_code error;
            std::filesystem::create_directories(target.parent_path(), error);
            if (error) {
                throw std::runtime_error("Database::open => cannot create directory for " + file);
            }
        }
        sqlite3* instance = nullptr;
        const int result = sqlite3_open_v2(file.c_str(), &instance, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr);
        if (result != SQLITE_OK) {
            const std::string detail = instance ? sqlite3_errmsg(instance) : sqlite3_errstr(result);
            sqlite3_close_v2(instance);
            throw std::runtime_error("Database::open => " + detail);
        }
        connection = instance;
        sqlite3_busy_timeout(connection, config.busy_timeout_millisecond);
        private_apply_pragmas();
        return *this;
    }
}
