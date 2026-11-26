std::vector<unsigned char> pixels{};   // 自己持有的像素:只用外部指针时这里是空的
unsigned char* data{nullptr};          // 像素首地址:可能是外部的,也可能指着上面的 vector
uint64_t identity{0};                  // 自带像素的唯一号(渲染侧认贴图身份用);外部像素为 0
int width{0};
int height{0};
int channels{4};
