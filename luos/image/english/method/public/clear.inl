namespace Gnik_luos {
    Image& Image::clear() {
        for (auto& entry : cache) {
            entry.second.clear();
        }
        cache.clear();
        pack.clear();
        return *this;
    }
}
