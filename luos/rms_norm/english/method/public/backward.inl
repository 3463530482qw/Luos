namespace Gnik_luos {
    inline void Rms_norm::backward(Tensor& input) {
        if (input.shape.size() != 2 || weight.shape.size() != 1 || result.shape != input.shape) {
            throw std::runtime_error("Rms_norm::backward => shape doesn't match");
        }
        if (head_count == 0 || weight.shape[0] == 0) {
            throw std::runtime_error("Rms_norm::backward => head count doesn't match");
        }
        size_t row_count = input.shape[0];
        size_t head_dim = weight.shape[0];
        size_t width = input.shape[1];
        if (width != head_dim * head_count || result.grad.size() != result.data.size()) {
            throw std::runtime_error("Rms_norm::backward => result grad is missing");
        }
        if (input.requires_grad && input.grad.size() != input.data.size()) {
            input.grad.assign(input.data.size(), 0.0f);
        }
        if (weight.requires_grad && weight.grad.size() != weight.data.size()) {
            weight.grad.assign(weight.data.size(), 0.0f);
        }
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
                float dot = 0.0f;
                for (size_t hidden = 0; hidden < head_dim; hidden++) {
                    dot += result.grad[base + hidden] * weight.data[hidden] * input.data[base + hidden];
                }
                float mean_grad = dot * (-0.5f * inv_rms * inv_rms * inv_rms);
                if (input.requires_grad) {
                    for (size_t hidden = 0; hidden < head_dim; hidden++) {
                        float value = input.data[base + hidden];
                        float direct = result.grad[base + hidden] * weight.data[hidden] * inv_rms;
                        float through_mean = mean_grad * (2.0f * value / static_cast<float>(head_dim));
                        input.grad[base + hidden] += direct + through_mean;
                    }
                }
                if (weight.requires_grad) {
                    for (size_t hidden = 0; hidden < head_dim; hidden++) {
                        weight.grad[hidden] += result.grad[base + hidden] * input.data[base + hidden] * inv_rms;
                    }
                }
            }
        }
    }
}
