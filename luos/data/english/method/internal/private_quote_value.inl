namespace Gnik_luos {
    inline std::string Database::private_quote_value(sqlite3_stmt* statement, int column) const {
        switch (sqlite3_column_type(statement, column)) {
            case SQLITE_NULL:
                return "NULL";
            case SQLITE_INTEGER:
                return std::to_string(sqlite3_column_int64(statement, column));
            case SQLITE_FLOAT: {
                char buffer[32];
                const auto conversion = std::to_chars(buffer, buffer + sizeof(buffer), sqlite3_column_double(statement, column));
                return std::string(buffer, conversion.ptr);
            }
            case SQLITE_BLOB: {
                const unsigned char* bytes = static_cast<const unsigned char*>(sqlite3_column_blob(statement, column));
                const int length = sqlite3_column_bytes(statement, column);
                std::string blob = "X'";
                for (int index = 0; index < length; ++index) {
                    static constexpr char digits[] = "0123456789ABCDEF";
                    blob.push_back(digits[bytes[index] >> 4]);
                    blob.push_back(digits[bytes[index] & 0x0F]);
                }
                blob.push_back('\'');
                return blob;
            }
            default: {
                const unsigned char* text = sqlite3_column_text(statement, column);
                return private_quote_text(text ? reinterpret_cast<const char*>(text) : "");
            }
        }
    }
}
