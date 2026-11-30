namespace Gnik_luos {
    inline void Database::private_write_file(std::string_view path, std::string_view content) const {
        if (path.empty()) {
            throw std::runtime_error("Database::write_file => path is empty");
        }
        const std::string target_text(path);
        const std::string temporary_text = target_text + ".tmp";
        const std::filesystem::path target = std::filesystem::path(private_wide_path(target_text));
        const std::filesystem::path temporary = std::filesystem::path(private_wide_path(temporary_text));
        if (target.has_parent_path()) {
            std::error_code error;
            std::filesystem::create_directories(target.parent_path(), error);
            if (error) {
                throw std::runtime_error("Database::write_file => cannot create directory for " + target_text);
            }
        }
        {
            std::ofstream stream(temporary, std::ios::binary | std::ios::trunc);
            if (!stream.is_open()) {
                throw std::runtime_error("Database::write_file => cannot open " + temporary_text);
            }
            stream.write(content.data(), static_cast<std::streamsize>(content.size()));
            stream.flush();
            if (!stream) {
                throw std::runtime_error("Database::write_file => cannot write " + temporary_text);
            }
        }
        const HANDLE handle = CreateFileW(temporary.native().c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (handle == INVALID_HANDLE_VALUE) {
            throw std::runtime_error("Database::write_file => cannot reopen " + temporary_text);
        }
        FlushFileBuffers(handle);
        CloseHandle(handle);
        private_move_file(temporary_text, target_text);
    }
}
