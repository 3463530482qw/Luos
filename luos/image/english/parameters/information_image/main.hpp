namespace Gnik_luos {
    class Information_image {
        public:
            #include "english/available/variable.inl"
        public:
            #include "english/available/function.inl"
        public:
            Information_image();
            Information_image(const Information_image& other);
            Information_image& operator=(const Information_image& other);
            Information_image(Information_image&& other) noexcept;
            Information_image& operator=(Information_image&& other) noexcept;
            ~Information_image();
    };
    using 图片信息 = Information_image;
}
#include "main.inl"
#include "english/method/public/assign.inl"
#include "english/method/public/move_assign.inl"
#include "english/method/public/clear.inl"
