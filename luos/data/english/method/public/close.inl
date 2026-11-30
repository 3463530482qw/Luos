namespace Gnik_luos {
    inline void Database::close() {
        std::scoped_lock lock(guard);
        if (!connection) {
            return;
        }
        sqlite3_wal_checkpoint_v2(connection, nullptr, SQLITE_CHECKPOINT_TRUNCATE, nullptr, nullptr);
        sqlite3_close_v2(connection);
        connection = nullptr;
    }
}
