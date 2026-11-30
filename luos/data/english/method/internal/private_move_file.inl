namespace Gnik_luos {
    inline void Database::private_move_file(std::string_view source, std::string_view target) const {
        const std::wstring wide_source = private_wide_path(source);
        const std::wstring wide_target = private_wide_path(target);
        if (!MoveFileExW(wide_source.c_str(), wide_target.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
            throw std::runtime_error("Database::move_file => cannot replace " + std::string(target) + " (error " + std::to_string(GetLastError()) + ")");
        }
    }
}
