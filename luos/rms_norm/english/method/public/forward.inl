namespace Gnik_luos {
    inline void Rms_norm::forward(const Tensor& input) {
        if (input.shape.size() != 2 || weight.shape.size() != 1) {
            throw std::runtime_error("Rms_norm::forward => shape rank is wrong");
        }
        size_t row_count = input.shape[0];
        size_t hidden_count = input.shape[1];
        if (hidden_count == 0 || weight.shape[0] != hidden_count) {
            throw std::runtime_error("Rms_norm::forward => hidden count doesn't match");
        }
        result.shape = input.shape;
        result.data.assign(input.data.size(), 0.0f);
        result.grad.clear();
        result.requires_grad = false;
        for (size_t row = 0; row < row_count; row++) {
            float mean_square = 0.0f;
            for (size_t hidden = 0; hidden < hidden_count; hidden++) {
                float value = input.data[row * hidden_count + hidden];
                mean_square += value * value;
            }
            mean_square /= static_cast<float>(hidden_count);
            float inv_rms = 1.0f / std::sqrt(mean_square + eps);
            for (size_t hidden = 0; hidden < hidden_count; hidden++) {
                result.data[row * hidden_count + hidden] = weight.data[hidden] * input.data[row * hidden_count + hidden] * inv_rms;
            }
        }
    }
}
