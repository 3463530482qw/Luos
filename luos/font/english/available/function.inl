Font& load(const std::string& path);
Glyph glyph(char32_t codepoint, double pixel_height);
std::shared_ptr<const Atlas_info> atlas(double pixel_height) const;
bool size_available(double pixel_height) const;
static int texture_side(double pixel_height);
static double default_advance();
static Information_image default_image(int side);
double ascent(double pixel_height) const;
double line_height(double pixel_height) const;
