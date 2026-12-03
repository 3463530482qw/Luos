namespace Gnik_luos {
    inline void Cross_entropy::forward(const Tensor& logits, const std::vector<int>& label) {
        if (logits.shape.size() != 2 || label.size() != logits.shape[0] || logits.shape[1] == 0) {
            throw std::runtime_error("Cross_entropy::forward => shape doesn't match");
        }
        size_t row_count = logits.shape[0];
        size_t vocab = logits.shape[1];
        target = label;
        prob.shape = logits.shape;
        prob.data.assign(logits.data.size(), 0.0f);
        prob.grad.clear();
        valid_count = 0;
        loss = 0.0f;
        for (size_t row = 0; row < row_count; row++) {
            int answer = label[row];
            if (answer == ignore_index) {
                continue;
            }
            if (answer < 0 || static_cast<size_t>(answer) >= vocab) {
                throw std::runtime_error("Cross_entropy::forward => label is out of range");
            }
            valid_count += 1;
            float max_logit = logits.data[row * vocab];
            for (size_t column = 1; column < vocab; column++) {
                float value = logits.data[row * vocab + column];
                if (value > max_logit) {
                    max_logit = value;
                }
            }
            float sum_exp = 0.0f;
            for (size_t column = 0; column < vocab; column++) {
                float value = std::exp(logits.data[row * vocab + column] - max_logit);
                prob.data[row * vocab + column] = value;
                sum_exp += value;
            }
            for (size_t column = 0; column < vocab; column++) {
                prob.data[row * vocab + column] /= sum_exp;
            }
            loss -= logits.data[row * vocab + static_cast<size_t>(answer)] - max_logit - std::log(sum_exp);
        }
        if (valid_count == 0) {
            throw std::runtime_error("Cross_entropy::forward => no valid label");
        }
        loss /= static_cast<float>(valid_count);
    }
}
