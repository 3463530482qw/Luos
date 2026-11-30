namespace Gnik_luos {
    inline std::string Database::library_version() const {
        return sqlite3_libversion();
    }
}
