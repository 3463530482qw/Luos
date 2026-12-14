namespace Gnik_luos {
    void Json::remove(std::string_view name) {
        const std::string key(name);
        data.erase(key);
        write_times.erase(key);
    }
}
