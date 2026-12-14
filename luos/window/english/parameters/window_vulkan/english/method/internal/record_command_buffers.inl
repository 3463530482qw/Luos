namespace Gnik_luos {
    void Window_vulkan::record_command_buffers() {
        // 清屏铺满整个交换链;视口与裁剪只覆盖画布内接矩形,四周余量留作灰边
        vk::Rect2D frame_area{vk::Offset2D{0, 0}, swapchain.extent};
        vk::Rect2D area = viewport_rect();
        // 深度每帧清成最远(1.0):先画的先落深度,后面的靠 LessOrEqual 比出来
        vk::ClearValue depth_clear{vk::ClearDepthStencilValue{1.0f, 0}};

        for (uint32_t index = 0; index < static_cast<uint32_t>(command_buffer.command_buffers.size()); index++) {
            command_buffer.begin(index);
            command_buffer.begin_render_pass(index, renderpass.render_pass, framebuffer.framebuffers[index], frame_area, renderpass.clear_value, depth_clear);
            command_buffer.set_viewport(index, area, area);
            ground.draw(command_buffer.command_buffers[index]);   // 地面先铺,线条压在上面
            line_render.draw(command_buffer.command_buffers[index]);
            command_buffer.end(index);
        }
    }
}
