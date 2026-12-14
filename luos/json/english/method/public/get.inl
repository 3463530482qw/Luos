namespace Gnik_luos {
    simdjson::dom::element Json::get(std::string_view name) {
        auto it = data.find(std::string(name));
        if (it == data.end()) {
            throw std::runtime_error("Json::get => The configuration file doesn't exist: " + std::string(name));
        }
        return it->second.root;
    }
}