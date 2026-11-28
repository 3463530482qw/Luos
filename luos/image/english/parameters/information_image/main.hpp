namespace Gnik_luos {
    class Information_image {   // 图片像素:可能借用外部指针,也可能自持一份;自持时拷贝走深拷贝,数据随命令按值传递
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
    };
    using 图片信息 = Information_image;
}
#include "main.inl"
#include "english/method/public/assign.inl"
#include "english/method/public/clear.inl"
