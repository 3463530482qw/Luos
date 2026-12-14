namespace Gnik_luos {
    double Window_vulkan::viewport_scale() const {
        return static_cast<double>(viewport.logic_aspectratio);
    }
}
