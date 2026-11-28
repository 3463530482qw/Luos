namespace Gnik_luos {
    inline void Scene::specify(const simdjson::dom::element& json, int ranking) {
        simdjson::dom::array array;
        if (json.get_array().get(array)) {
            throw std::runtime_error("Scene::specify => JSON is not an array");
        }
        if (ranking < 0) {
            throw std::runtime_error("Scene::specify => ranking is negative");
        }
        simdjson::dom::element element;
        if (array.at(static_cast<std::size_t>(ranking)).get(element)) {
            throw std::runtime_error("Scene::specify => ranking is out of range");
        }
        std::string_view target;
        if (element.get_string().get(target)) {
            throw std::runtime_error("Scene::specify => target is not a string");
        }
        goal_scene = target;
    }
}
