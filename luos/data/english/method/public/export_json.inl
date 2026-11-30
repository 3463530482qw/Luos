namespace Gnik_luos {
    inline void Database::export_json(std::string_view table, std::string_view path) {
        std::scoped_lock lock(guard);
        private_ensure_opened();
        if (table.empty()) {
            throw std::runtime_error("Database::export_json => table is empty");
        }
        if (path.empty()) {
            throw std::runtime_error("Database::export_json => path is empty");
        }
        const std::string sql = "SELECT * FROM " + private_quote_identifier(table);
        sqlite3_stmt* prepared = nullptr;
        if (sqlite3_prepare_v2(connection, sql.c_str(), -1, &prepared, nullptr) != SQLITE_OK) {
            throw std::runtime_error("Database::export_json => " + std::string(sqlite3_errmsg(connection)));
        }
        std::string content = "[\n";
        bool first_row = true;
        int step = SQLITE_OK;
        const int columns = sqlite3_column_count(prepared);
        try {
            while ((step = sqlite3_step(prepared)) == SQLITE_ROW) {
                if (!first_row) {
                    content += ",\n";
                }
                first_row = false;
                content += "  {";
                for (int column = 0; column < columns; ++column) {
                    if (column > 0) {
                        content += ", ";
                    }
                    content += private_escape_json(sqlite3_column_name(prepared, column));
                    content += ": ";
                    const int type = sqlite3_column_type(prepared, column);
                    if (type == SQLITE_NULL) {
                        content += "null";
                    } else if (type == SQLITE_INTEGER) {
                        content += std::to_string(sqlite3_column_int64(prepared, column));
                    } else if (type == SQLITE_FLOAT) {
                        char buffer[32];
                        const auto conversion = std::to_chars(buffer, buffer + sizeof(buffer), sqlite3_column_double(prepared, column));
                        content.append(buffer, conversion.ptr);
                    } else {
                        const unsigned char* text = sqlite3_column_text(prepared, column);
                        content += private_escape_json(text ? reinterpret_cast<const char*>(text) : "");
                    }
                }
                content += "}";
            }
            if (step != SQLITE_DONE) {
                throw std::runtime_error("Database::export_json => " + std::string(sqlite3_errmsg(connection)));
            }
        } catch (...) {
            sqlite3_finalize(prepared);
            throw;
        }
        sqlite3_finalize(prepared);
        content += "\n]\n";
        private_write_file(path, content);
    }
}
