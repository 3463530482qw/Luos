namespace Gnik_luos {
    Image& Image::forget(const std::string& path) {
        auto found = cache.find(path);
        if (found == cache.end()) {
            return *this;
        }
        (*found).second.clear();
        cache.erase(found);
        return *this;
    }
}
