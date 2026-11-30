namespace Gnik_luos {
    inline void Database::transaction(const std::function<void()>& body) {
        std::scoped_lock lock(guard);
        private_ensure_opened();
        if (!body) {
            throw std::runtime_error("Database::transaction => body is empty");
        }
        execute("BEGIN IMMEDIATE");
        try {
            body();
        } catch (...) {
            execute("ROLLBACK");
            throw;
        }
        execute("COMMIT");
    }
}
