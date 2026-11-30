namespace Gnik_luos {
    void Json::refresh(std::string_view json_path, std::string_view name) {
        if (data.find(name.data()) == data.end()) {
            throw std::runtime_error(std::string("Json::refresh => The configuration file doesn't exist: ") + name.data());
        }
        std::error_code error;
        const std::filesystem::file_time_type current =
            std::filesystem::last_write_time(std::string(json_path), error);
        if (error) {
            throw std::runtime_error(
                "Json::refresh => Failed to read the write time of " + std::string(json_path) + ": " + error.message());
        }
        auto [time, inserted] = write_times.try_emplace(name.data(), current);
        if (inserted || current == time->second) {
            return;
        }
        add(json_path, name);
        time->second = current;
    }
}
