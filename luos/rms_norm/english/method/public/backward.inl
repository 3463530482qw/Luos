namespace Gnik_luos {
    inline void Rms_norm::backward(Tensor& input) {
        if (input.shape.size() != 2 || weight.shape.size() != 1 || result.shape != input.shape) {
            throw std::runtime_error("Rms_norm::backward => shape doesn't match");
        }
        size_t row_count = input.shape[0];
        size_t hidden_count = input.shape[1];
        if (hidden_count == 0 || weight.shape[0] != hidden_count || result.grad.size() != result.data.size()) {
            throw std::runtime_error("Rms_norm::backward => result grad is missing");
        }
        if (input.requires_grad && input.grad.size() != input.data.size()) {
            input.grad.assign(input.data.size(), 0.0f);
        }
        if (weight.requires_grad && weight.grad.size() != weight.data.size()) {
            weight.grad.assign(weight.data.size(), 0.0f);
        }
        for (size_t row = 0; row < row_count; row++) {
            float mean_square = 0.0f;
            for (size_t hidden = 0; hidden < hidden_count; hidden++) {
                float value = input.data[row * hidden_count + hidden];
                mean_square += value * value;
            }
            mean_square /= static_cast<float>(hidden_count);
            float inv_rms = 1.0f / std::sqrt(mean_square + eps);
            float dot = 0.0f;
            for (size_t hidden = 0; hidden < hidden_count; hidden++) {
                dot += result.grad[row * hidden_count + hidden] * weight.data[hidden] * input.data[row * hidden_count + hidden];
            }
            float mean_grad = dot * (-0.5f * inv_rms * inv_rms * inv_rms);
            if (input.requires_grad) {
                for (size_t hidden = 0; hidden < hidden_count; hidden++) {
                    float value = input.data[row * hidden_count + hidden];
                    float direct = result.grad[row * hidden_count + hidden] * weight.data[hidden] * inv_rms;
                    float through_mean = mean_grad * (2.0f * value / static_cast<float>(hidden_count));
                    input.grad[row * hidden_count + hidden] += direct + through_mean;
                }
            }
            if (weight.requires_grad) {
                for (size_t hidden = 0; hidden < hidden_count; hidden++) {
                    weight.grad[hidden] += result.grad[row * hidden_count + hidden] * input.data[row * hidden_count + hidden] * inv_rms;
                }
            }
        }
    }
}
