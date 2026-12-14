namespace Gnik_luos {
    void Scene::load(std::string_view dll_path, std::string_view function_name) {
        const std::string path(dll_path);
        const std::string name(function_name);
        data.erase(name);
        auto it = private_data.find(name);
        if (it != private_data.end()) {
            FreeLibrary(it->second);
            private_data.erase(it);
        }
        auto handle = LoadLibraryA(path.c_str());
        if (!handle) {
            throw std::runtime_error("Scene::load => Failed to load DLL: " + path);
        }
        auto function = reinterpret_cast<void(*)()>(GetProcAddress(handle, name.c_str()));
        if (function) {
            data[name] = function;
            private_data[name] = handle;
        } else {
            FreeLibrary(handle);
            throw std::runtime_error("Scene::load => Function " + name + " not found in " + path);
        }
    }

    void Scene::batch_load(const simdjson::dom::element& json, std::string_view type) {
        if (json.get_object().get(json_object)) {
            throw std::runtime_error("Scene::batch_load => batch_load: JSON is not an object");
        }

        if (json_object.at_key(type).get(config) || !config.is_object()) {
            throw std::runtime_error(std::string("Scene::batch_load => batch_load: type \"") + std::string(type) + std::string("\" not found or not an object"));
        }
        
        for (auto field : config.get_object()) {
            if (field.value.get_string().get(temporary_path)) {
                throw std::runtime_error(
                    std::string("Scene::batch_load => batch_load: path for \"") +
                    std::string(field.key) +
                    std::string("\" is not a string")
                );
            }
            load(std::string(temporary_path), field.key);
        }
    }
}