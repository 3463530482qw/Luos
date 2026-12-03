namespace Gnik_luos {
    inline void Adamw::clip_grad(float max_norm) {
        if (max_norm < 0.0f) {
            throw std::runtime_error("Adamw::clip_grad => max norm is negative");
        }
        float square = 0.0f;
        for (Tensor* item : parameter) {
            Tensor& value = *item;
            if (!value.requires_grad || value.grad.size() != value.data.size()) {
                continue;
            }
            for (float grad : value.grad) {
                square += grad * grad;
            }
        }
        float norm = std::sqrt(square);
        float scale = max_norm / (norm + 1.0e-6f);
        if (scale >= 1.0f) {
            return;
        }
        for (Tensor* item : parameter) {
            Tensor& value = *item;
            if (!value.requires_grad || value.grad.size() != value.data.size()) {
                continue;
            }
            for (float& grad : value.grad) {
                grad *= scale;
            }
        }
    }
}
