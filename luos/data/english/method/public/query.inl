namespace Gnik_luos {
    inline Database_rows Database::query(std::string_view statement, const std::vector<std::string>& parameters) {
        std::scoped_lock lock(guard);
        private_ensure_opened();
        if (statement.empty()) {
            throw std::runtime_error("Database::query => statement is empty");
        }
        const std::string sql(statement);
        sqlite3_stmt* prepared = nullptr;
        if (sqlite3_prepare_v2(connection, sql.c_str(), -1, &prepared, nullptr) != SQLITE_OK) {
            throw std::runtime_error("Database::query => " + std::string(sqlite3_errmsg(connection)));
        }
        Database_rows rows;
        int step = SQLITE_OK;
        const int columns = sqlite3_column_count(prepared);
        try {
            if (!parameters.empty()) {
                private_bind(prepared, parameters, "Database::query");
            }
            while ((step = sqlite3_step(prepared)) == SQLITE_ROW) {
                Database_row row;
                row.reserve(static_cast<size_t>(columns));
                for (int column = 0; column < columns; ++column) {
                    const unsigned char* text = sqlite3_column_text(prepared, column);
                    row.emplace_back(text ? reinterpret_cast<const char*>(text) : "");
                }
                rows.emplace_back(std::move(row));
            }
            if (step != SQLITE_DONE) {
                throw std::runtime_error("Database::query => " + std::string(sqlite3_errmsg(connection)));
            }
        } catch (...) {
            sqlite3_finalize(prepared);
            throw;
        }
        sqlite3_finalize(prepared);
        return rows;
    }
}
