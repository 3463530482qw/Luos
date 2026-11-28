#include "english/parameters/window_info/main.hpp"
#include "english/parameters/create_info/main.hpp"
#include "english/parameters/time/main.hpp"
#include "english/parameters/mouse/main.hpp"
#include "english/parameters/key_board/main.hpp"
#include "english/parameters/anchor/main.hpp"
#include "english/parameters/world/main.hpp"
#include "english/parameters/draw/main.hpp"
#include "english/parameters/camera/main.hpp"
#include "english/parameters/window_vulkan/main.hpp"
namespace Gnik_luos {
    class Window {
        public:
            #include "english/available/variable.inl"
        public:
            #include "english/available/function.inl"
            #include "中文/可用/函数.inl"
        private:
            #include "english/available/internal/variable.inl"
        private:
            #include "english/available/internal/function.inl"
        public:
            Window();
            ~Window();
    };
    using 窗口 = Window;
}
#include "english/method/public/position_adjustment/main.inl"
#include "english/method/public/resize.inl"
#include "english/method/public/resize_i.inl"
#include "english/method/public/resize_d.inl"
#include "english/method/internal/setting/apply_window_size.inl"
#include "english/method/public/setting/setting.inl"
#include "english/method/public/create.inl"
#include "english/method/public/sync_viewport.inl"
#include "english/method/public/draw.inl"
#include "english/method/internal/mouse_update.inl"
#include "english/method/internal/window_resize.inl"
#include "english/method/public/icon.inl"
#include "english/method/internal/event_handling.inl"
#include "english/method/internal/router.inl"
#include "english/method/public/run.inl"
#include "english/method/public/close.inl"
#include "main.inl"
