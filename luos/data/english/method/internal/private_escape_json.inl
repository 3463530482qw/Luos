namespace Gnik_luos {
    inline std::string Database::private_escape_json(std::string_view text) const {
        std::string escaped;
        escaped.reserve(text.size() + 2);
        escaped.push_back('"');
        for (char character : text) {
            switch (character) {
                case '"':
                    escaped += "\\\"";
                    break;
                case '\\':
                    escaped += "\\\\";
                    break;
                case '\b':
                    escaped += "\\b";
                    break;
                case '\f':
                    escaped += "\\f";
                    break;
                case '\n':
                    escaped += "\\n";
                    break;
                case '\r':
                    escaped += "\\r";
                    break;
                case '\t':
                    escaped += "\\t";
                    break;
                default:
                    if (static_cast<unsigned char>(character) < 0x20) {
                        static constexpr char digits[] = "0123456789abcdef";
                        escaped += "\\u00";
                        escaped.push_back(digits[(static_cast<unsigned char>(character) >> 4) & 0x0F]);
                        escaped.push_back(digits[static_cast<unsigned char>(character) & 0x0F]);
                    } else {
                        escaped.push_back(character);
                    }
                    break;
            }
        }
        escaped.push_back('"');
        return escaped;
    }
}
