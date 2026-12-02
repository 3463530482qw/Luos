#include "english/parameters/glyph.inl"
#include "english/parameters/atlas_info.inl"
namespace Gnik_luos {
    class Font {
        public:
            #include "english/available/function.inl"
        private:
            #include "english/available/internal/variable.inl"
            #include "english/available/internal/function.inl"
        public:
            Font();
            ~Font();
    };
    using 字体 = Font;
}
#include "english/method/public/load.inl"
#include "english/method/public/glyph.inl"
#include "english/method/public/atlas.inl"
#include "english/method/public/size_available.inl"
#include "english/method/public/default_advance.inl"
#include "english/method/public/default_image.inl"
#include "english/method/public/ascent.inl"
#include "english/method/public/line_height.inl"
#include "english/method/internal/private_power_of_two.inl"
#include "english/method/internal/private_scale.inl"
#include "english/method/internal/private_load.inl"
#include "english/method/internal/private_glyph_bound.inl"
#include "english/method/internal/private_pad.inl"
#include "english/method/internal/private_place.inl"
#include "english/method/internal/private_bake.inl"
#include "english/method/internal/private_rebuild.inl"
#include "main.inl"
