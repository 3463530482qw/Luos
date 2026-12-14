namespace Gnik_luos {
    // 光标换算只做"屏幕像素 → 画布坐标":先扣掉窗口内接矩形的灰边偏移,
    // 再按画布缩放折算成世界单位并夹在画布内。第 6.4 条要求窗口层不再穿透火山子模块取数,
    // 所以灰边偏移与缩放改由 window_vulkan 暴露只读访问器
    void Window::mouse_update(float mouse_x, float mouse_y) {
        const double viewport_scale = window_vulkan.viewport_scale();
        const double scale = (viewport_scale > 0.0) ? viewport_scale : 1.0;
        mouse.x = std::clamp(
            (static_cast<double>(mouse_x) - static_cast<double>(window_vulkan.viewport_origin_x())) / scale,
            0.0,
            static_cast<double>(logic_width)
        );
        mouse.y = std::clamp(
            (static_cast<double>(mouse_y) - static_cast<double>(window_vulkan.viewport_origin_y())) / scale,
            0.0,
            static_cast<double>(logic_height)
        );
    }
}
