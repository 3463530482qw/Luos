namespace Gnik_luos {
    inline void Database::private_ensure_opened() const {
        if (!connection) {
            throw std::runtime_error("Database => the database is not opened");
        }
    }
}
