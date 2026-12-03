namespace Gnik_luos {
    inline void Cross_entropy::backward(Tensor& logits) {
        if (logits.shape != prob.shape || target.size() != logits.shape[0] || valid_count == 0) {
            throw std::runtime_error("Cross_entropy::backward => shape doesn't match");
        }
        if (!logits.requires_grad) {
            return;
        }
        if (logits.grad.size() != logits.data.size()) {
            logits.grad.assign(logits.data.size(), 0.0f);
        }
        size_t row_count = logits.shape[0];
        size_t vocab = logits.shape[1];
        float scale = 1.0f / static_cast<float>(valid_count);
        for (size_t row = 0; row < row_count; row++) {
            if (target[row] == ignore_index) {
                continue;
            }
            for (size_t column = 0; column < vocab; column++) {
                float mark = column == static_cast<size_t>(target[row]) ? 1.0f : 0.0f;
                logits.grad[row * vocab + column] += (prob.data[row * vocab + column] - mark) * scale;
            }
        }
    }
}
