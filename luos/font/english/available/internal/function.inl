int private_power_of_two(int value);
double private_scale(double pixel_height) const;
void private_load();
int private_glyph_bound(double scale) const;
std::array<int, 4> private_pad(int width, int height);
bool private_place(Atlas_info& target, const unsigned char* bitmap, int width, int height, Glyph& metric);
Glyph private_bake(std::shared_ptr<Atlas_info>& target, char32_t codepoint, double scale, float advance);
void private_rebuild(std::shared_ptr<Atlas_info>& target);
