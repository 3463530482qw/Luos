#include "english/parameters/information_image/main.hpp"
namespace Gnik_luos {
    class Image {
        public:
            #include "english/available/variable.inl"
        public:
            #include "english/available/function.inl"
        private:
            #include "english/available/internal/variable.inl"
    };
    using 图片 = Image;
}
#include "english/method/internal/next_texture_identity.inl"
#include "english/method/public/load.inl"
#include "english/method/public/find.inl"
#include "english/method/public/forget.inl"
#include "english/method/public/save.inl"
#include "english/method/public/clear.inl"
