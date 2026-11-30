namespace Gnik_luos {
    inline int Database::execute(std::string_view statement, const std::vector<std::string>& parameters) {
        std::scoped_lock lock(guard);
        private_ensure_opened();
        if (statement.empty()) {
            throw std::runtime_error("Database::execute => statement is empty");
        }
        const std::string sql(statement);
        if (parameters.empty()) {
            char* message = nullptr;
            const int result = sqlite3_exec(connection, sql.c_str(), nullptr, nullptr, &message);
            if (result != SQLITE_OK) {
                const std::string detail = message ? message : sqlite3_errmsg(connection);
                sqlite3_free(message);
                throw std::runtime_error("Database::execute => " + detail);
            }
            return sqlite3_changes(connection);
        }
        sqlite3_stmt* prepared = nullptr;
        if (sqlite3_prepare_v2(connection, sql.c_str(), -1, &prepared, nullptr) != SQLITE_OK) {
            throw std::runtime_error("Database::execute => " + std::string(sqlite3_errmsg(connection)));
        }
        int step = SQLITE_OK;
        try {
            private_bind(prepared, parameters, "Database::execute");
            while ((step = sqlite3_step(prepared)) == SQLITE_ROW) {
            }
            if (step != SQLITE_DONE) {
                throw std::runtime_error("Database::execute => " + std::string(sqlite3_errmsg(connection)));
            }
        } catch (...) {
            sqlite3_finalize(prepared);
            throw;
        }
        sqlite3_finalize(prepared);
        return sqlite3_changes(connection);
    }
}
