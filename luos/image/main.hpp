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
#include "english/available/internal/function.inl"
#include "english/load.inl"
#include "english/find.inl"
#include "english/forget.inl"
#include "english/save.inl"
#include "english/clear.inl"
