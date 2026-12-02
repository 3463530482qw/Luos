namespace Gnik_luos {
    Information_image& Image::find(const std::string& path) {
        auto found = cache.find(path);
        if (found != cache.end()) {
            return (*found).second;
        }
        Information_image image;
        image.data = stbi_load(path.c_str(), &image.width, &image.height, nullptr, 4);
        if (!image.data) {
            throw std::runtime_error(std::string("Image::find => Image failed to load: ") + path + " (" + stbi_failure_reason() + ")");
        }
        auto placed = cache.emplace(path, image);
        return (*placed.first).second;
    }
}
