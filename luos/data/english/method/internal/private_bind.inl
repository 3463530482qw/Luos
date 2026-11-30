namespace Gnik_luos {
    inline void Database::private_bind(sqlite3_stmt* statement, const std::vector<std::string>& parameters, std::string_view method) const {
        const int count = sqlite3_bind_parameter_count(statement);
        if (static_cast<int>(parameters.size()) != count) {
            throw std::runtime_error(std::string(method) + " => parameter quantity mismatch: " + std::to_string(parameters.size()) + " given, " + std::to_string(count) + " expected");
        }
        for (int index = 0; index < count; ++index) {
            const std::string& parameter = parameters[static_cast<size_t>(index)];
            if (sqlite3_bind_text(statement, index + 1, parameter.c_str(), static_cast<int>(parameter.size()), SQLITE_TRANSIENT) != SQLITE_OK) {
                throw std::runtime_error(std::string(method) + " => cannot bind parameter " + std::to_string(index + 1));
            }
        }
    }
}
