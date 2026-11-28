namespace Gnik_luos {
    class Window_time {
        public:
            #include "english/available/variable.inl"
            #include "中文/可用/变量.inl"
        public:
            #include "english/available/function.inl"
        private:
            #include "english/available/internal/variable.inl"
        private:
            #include "english/available/internal/function.inl"
        public:
            Window_time();
            ~Window_time();
    };
    using 窗口时间 = Window_time;
}
#include "english/method/public/load.inl"
#include "english/method/internal/time.inl"
#include "english/method/internal/youklx_frame_time.inl"
#include "english/method/internal/ema_frame_time.inl"
#include "english/method/internal/sleep.inl"
#include "english/method/public/router.inl"
#include "english/method/public/update.inl"
#include "main.inl"
