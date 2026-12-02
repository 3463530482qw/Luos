namespace Gnik_luos {
    Information_image::Information_image() = default;

    Information_image::Information_image(const Information_image& other)
        : pixels(other.pixels),
          data(other.pixels.empty() ? other.data : pixels.data()),
          identity(other.identity),
          width(other.width),
          height(other.height),
          channels(other.channels) {}

    Information_image::Information_image(Information_image&& other) noexcept
        : pixels(std::move(other.pixels)),
          data(pixels.empty() ? other.data : pixels.data()),
          identity(other.identity),
          width(other.width),
          height(other.height),
          channels(other.channels) {}

    Information_image::~Information_image() = default;
}
