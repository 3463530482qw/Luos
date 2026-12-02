namespace Gnik_luos {
    Image::Image() = default;

    Image::Image(Image&& other) noexcept
        : pack(std::move(other.pack)),
          cache(std::move(other.cache)) {}

    Image& Image::operator=(Image&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        clear();
        pack = std::move(other.pack);
        cache = std::move(other.cache);
        return *this;
    }

    Image::~Image() {
        clear();
    }
}
