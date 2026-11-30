namespace Gnik_luos {
    inline int Database::schema_version() {
        std::scoped_lock lock(guard);
        private_ensure_opened();
        const Database_rows rows = query("PRAGMA user_version");
        if (rows.empty() || rows[0].empty()) {
            return 0;
        }
        return std::stoi(rows[0][0]);
    }
}
