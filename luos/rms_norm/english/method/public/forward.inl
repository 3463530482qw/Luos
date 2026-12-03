namespace Gnik_luos {
    inline void Rms_norm::forward(const Tensor& input) {
        if (input.shape.size() != 2 || weight.shape.size() != 1) {
            throw std::runtime_error("Rms_norm::forward => shape rank is wrong");
        }
        if (head_count == 0 || weight.shape[0] == 0) {
            throw std::runtime_error("Rms_norm::forward => head count doesn't match");
        }
        size_t row_count = input.shape[0];
        size_t head_dim = weight.shape[0];
        size_t width = input.shape[1];
        if (width != head_dim * head_count) {
            throw std::runtime_error("Rms_norm::forward => hidden count doesn't match");
        }
        result.shape = input.shape;
        result.data.assign(input.data.size(), 0.0f);
        result.grad.clear();
        result.requires_grad = false;
        for (size_t row = 0; row < row_count; row++) {
            for (size_t head = 0; head < head_count; head++) {
                size_t base = row * width + head * head_dim;
                float mean_square = 0.0f;
                for (size_t hidden = 0; hidden < head_dim; hidden++) {
                    float value = input.data[base + hidden];
                    mean_square += value * value;
                }
                mean_square /= static_cast<float>(head_dim);
                float inv_rms = 1.0f / std::sqrt(mean_square + eps);
                for (size_t hidden = 0; hidden < head_dim; hidden++) {
                    result.data[base + hidden] = weight.data[hidden] * input.data[base + hidden] * inv_rms;
                }
            }
        }
    }
}
