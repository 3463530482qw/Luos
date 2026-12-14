namespace Gnik_luos {
    Image& Image::batch_load(const simdjson::dom::element& json, std::string_view type) {
        simdjson::dom::object json_object{};
        simdjson::dom::element config{};
        std::string_view temporary_path{};
        if (json.get_object().get(json_object)) {
            throw std::runtime_error("Image::batch_load => JSON load failed");
        }
        if (json_object.at_key(type).get(config) || !config.is_object()) {
            throw std::runtime_error(
                std::string("Image::batch_load => \"") +
                std::string(type) +
                std::string("\" does not exist")
            );
        }
        pack.emplace_back();
        for (auto field : config.get_object()) {
            if (field.value.get_string().get(temporary_path)) {
                throw std::runtime_error(
                    std::string("Image::batch_load => path for \"") +
                    std::string(field.key) +
                    std::string("\" is not a string")
                );
            }
            pack.back().push_back(find(std::string(temporary_path)));
        }
        return *this;
    }
}
