namespace Gnik_luos {
    inline bool Database::healthy() {
        std::scoped_lock lock(guard);
        private_ensure_opened();
        const Database_rows rows = query("PRAGMA quick_check");
        return !rows.empty() && !rows[0].empty() && rows[0][0] == "ok";
    }
}
