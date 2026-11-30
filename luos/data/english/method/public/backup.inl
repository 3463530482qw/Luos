namespace Gnik_luos {
    inline void Database::backup(std::string_view path) {
        std::scoped_lock lock(guard);
        private_ensure_opened();
        if (path.empty()) {
            throw std::runtime_error("Database::backup => path is empty");
        }
        const std::string target_text(path);
        const std::string temporary_text = target_text + ".tmp";
        const std::filesystem::path temporary = std::filesystem::path(private_wide_path(temporary_text));
        std::error_code error;
        if (temporary.has_parent_path()) {
            std::filesystem::create_directories(temporary.parent_path(), error);
            if (error) {
                throw std::runtime_error("Database::backup => cannot create directory for " + target_text);
            }
        }
        std::filesystem::remove(temporary, error);
        execute("VACUUM INTO " + private_quote_text(temporary_text));
        private_move_file(temporary_text, target_text);
    }
}
