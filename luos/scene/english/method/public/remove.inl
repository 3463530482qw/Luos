namespace Gnik_luos {
    Scene& Scene::remove(std::string_view function_name) {
        const std::string name(function_name);
        if (current_scene == name) {
            return *this;
        }

        data.erase(name);

        auto it = private_data.find(name);
        if (it != private_data.end()) {
            FreeLibrary(it->second);
            private_data.erase(it);
        }

        return *this;
    }
}