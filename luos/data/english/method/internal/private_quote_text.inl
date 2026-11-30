namespace Gnik_luos {
    inline std::string Database::private_quote_text(std::string_view text) const {
        std::string quoted;
        quoted.reserve(text.size() + 2);
        quoted.push_back('\'');
        for (char character : text) {
            if (character == '\'') {
                quoted.push_back('\'');
            }
            quoted.push_back(character);
        }
        quoted.push_back('\'');
        return quoted;
    }
}
