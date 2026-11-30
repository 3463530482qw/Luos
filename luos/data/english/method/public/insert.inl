namespace Gnik_luos {
    inline long long Database::insert(std::string_view statement, const std::vector<std::string>& parameters) {
        std::scoped_lock lock(guard);
        private_ensure_opened();
        if (statement.empty()) {
            throw std::runtime_error("Database::insert => statement is empty");
        }
        const std::string sql(statement);
        sqlite3_stmt* prepared = nullptr;
        if (sqlite3_prepare_v2(connection, sql.c_str(), -1, &prepared, nullptr) != SQLITE_OK) {
            throw std::runtime_error("Database::insert => " + std::string(sqlite3_errmsg(connection)));
        }
        int step = SQLITE_OK;
        try {
            if (!parameters.empty()) {
                private_bind(prepared, parameters, "Database::insert");
            }
            while ((step = sqlite3_step(prepared)) == SQLITE_ROW) {
            }
            if (step != SQLITE_DONE) {
                throw std::runtime_error("Database::insert => " + std::string(sqlite3_errmsg(connection)));
            }
        } catch (...) {
            sqlite3_finalize(prepared);
            throw;
        }
        sqlite3_finalize(prepared);
        return sqlite3_last_insert_rowid(connection);
    }
}
