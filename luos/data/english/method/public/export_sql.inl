namespace Gnik_luos {
    inline void Database::export_sql(std::string_view path) {
        std::scoped_lock lock(guard);
        private_ensure_opened();
        if (path.empty()) {
            throw std::runtime_error("Database::export_sql => path is empty");
        }
        const Database_rows tables = query(
            "SELECT name, sql FROM sqlite_master WHERE type = 'table' AND name NOT LIKE 'sqlite_%' ORDER BY name");
        std::string content = "PRAGMA foreign_keys=OFF;\nBEGIN TRANSACTION;\n";
        for (const Database_row& table : tables) {
            if (table.size() < 2 || table[1].empty()) {
                continue;
            }
            content += table[1] + ";\n";
            const std::string sql = "SELECT * FROM " + private_quote_identifier(table[0]);
            sqlite3_stmt* prepared = nullptr;
            if (sqlite3_prepare_v2(connection, sql.c_str(), -1, &prepared, nullptr) != SQLITE_OK) {
                throw std::runtime_error("Database::export_sql => " + std::string(sqlite3_errmsg(connection)));
            }
            int step = SQLITE_OK;
            const int columns = sqlite3_column_count(prepared);
            try {
                while ((step = sqlite3_step(prepared)) == SQLITE_ROW) {
                    content += "INSERT INTO " + private_quote_identifier(table[0]) + " VALUES (";
                    for (int column = 0; column < columns; ++column) {
                        if (column > 0) {
                            content += ", ";
                        }
                        content += private_quote_value(prepared, column);
                    }
                    content += ");\n";
                }
                if (step != SQLITE_DONE) {
                    throw std::runtime_error("Database::export_sql => " + std::string(sqlite3_errmsg(connection)));
                }
            } catch (...) {
                sqlite3_finalize(prepared);
                throw;
            }
            sqlite3_finalize(prepared);
        }
        const Database_rows indexes = query(
            "SELECT sql FROM sqlite_master WHERE type = 'index' AND sql IS NOT NULL ORDER BY name");
        for (const Database_row& index : indexes) {
            if (!index.empty() && !index[0].empty()) {
                content += index[0] + ";\n";
            }
        }
        content += "COMMIT;\n";
        private_write_file(path, content);
    }
}
