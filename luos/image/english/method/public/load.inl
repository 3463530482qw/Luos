namespace Gnik_luos {
    Image& Image::load(const char* path) {
        Information_image& image = find(std::string(path));
        pack.emplace_back();
        pack.back().push_back(image);
        return *this;
    }
}
