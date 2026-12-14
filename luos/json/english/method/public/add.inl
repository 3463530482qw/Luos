namespace Gnik_luos {
    void Json::add(std::string_view json_path, std::string_view name) {
        const std::string key(name);
        auto [it, inserted] = data.try_emplace(key);
        simdjson::dom::element root;
        if (it->second.parser.load(json_path).get(root)) {
            if (inserted) {
                data.erase(it);
            }
            throw std::runtime_error("Json::add => Failed to load the configuration file: " + std::string(json_path));
        }
        it->second.root = root;
    }
}
