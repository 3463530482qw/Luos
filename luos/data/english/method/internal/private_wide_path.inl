namespace Gnik_luos {
    inline std::wstring Database::private_wide_path(std::string_view text) const {
        if (text.empty()) {
            return std::wstring();
        }
        const int length = MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
        if (length <= 0) {
            throw std::runtime_error("Database::wide_path => cannot convert path to UTF-16");
        }
        std::wstring wide(static_cast<size_t>(length), L'\0');
        if (MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), wide.data(), length) != length) {
            throw std::runtime_error("Database::wide_path => cannot convert path to UTF-16");
        }
        return wide;
    }
}
