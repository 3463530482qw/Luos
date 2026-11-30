namespace Gnik_luos {
    inline std::string Database::private_quote_identifier(std::string_view name) const {
        std::string quoted;
        quoted.reserve(name.size() + 2);
        quoted.push_back('"');
        for (char character : name) {
            if (character == '"') {
                quoted.push_back('"');
            }
            quoted.push_back(character);
        }
        quoted.push_back('"');
        return quoted;
    }
}
