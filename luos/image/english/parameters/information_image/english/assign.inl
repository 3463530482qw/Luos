namespace Gnik_luos {
    Information_image& Information_image::operator=(const Information_image& other) {
        if (this == &other) {
            return *this;
        }
        pixels = other.pixels;
        data = pixels.empty() ? other.data : pixels.data();
        identity = other.identity;
        width = other.width;
        height = other.height;
        channels = other.channels;
        return *this;
    }

    Information_image& Information_image::operator=(Information_image&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        pixels = std::move(other.pixels);
        data = pixels.empty() ? other.data : pixels.data();
        identity = other.identity;
        width = other.width;
        height = other.height;
        channels = other.channels;
        return *this;
    }
}
