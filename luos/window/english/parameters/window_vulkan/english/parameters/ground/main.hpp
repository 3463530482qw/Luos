#include "english/parameters/push_constants.inl"
namespace Gnik_luos {
    class Vulkan;
    class Vulkan_ground {
        public:
            #include "english/available/variable.inl"
        public:
            Vulkan_ground(Camera& camera_layer);   // 相机在构造期绑死,之后一路有效
            #include "english/available/function.inl"
        private:
            #include "english/available/internal/variable.inl"
            #include "english/available/internal/function.inl"
    };
}
#include "english/method/public/main.inl"
#include "english/method/public/create.inl"
#include "english/method/public/prepare.inl"
#include "english/method/public/draw.inl"
#include "english/method/public/destroy.inl"
#include "english/method/internal/load_shader.inl"
#include "english/method/internal/create_pipeline.inl"
