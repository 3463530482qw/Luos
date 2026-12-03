namespace Gnik_luos {
    inline void Rope::prepare(size_t sequence, size_t head_dim) {
        if (sequence == 0 || head_dim == 0 || head_dim % 2 != 0) {
            throw std::runtime_error("Rope::prepare => head dim is not even");
        }
        size_t half = head_dim / 2;
        std::vector<float> freq(half, 0.0f);
        for (size_t index = 0; index < half; index++) {
            float exponent = static_cast<float>(2 * index) / static_cast<float>(head_dim);
            freq[index] = 1.0f / std::pow(base, exponent);
        }
        float scale = 1.0f;
        if (yarn) {
            scale = attention_factor;
            if (yarn_factor > 0.0f && yarn_original > 0.0f && static_cast<float>(sequence) > yarn_original) {
                float pi = 3.141592653589793f;
                auto inverse = [&](float beta) {
                    float ratio = yarn_original / (beta * 2.0f * pi);
                    if (ratio <= 0.0f) {
                        return 0.0f;
                    }
                    return (static_cast<float>(head_dim) * std::log(ratio)) / (2.0f * std::log(base));
                };
                int low = static_cast<int>(std::floor(inverse(yarn_beta_fast)));
                int high = static_cast<int>(std::ceil(inverse(yarn_beta_slow)));
                if (low < 0) {
                    low = 0;
                }
                if (high > static_cast<int>(half) - 1) {
                    high = static_cast<int>(half) - 1;
                }
                float span = static_cast<float>(high - low);
                if (span < 0.001f) {
                    span = 0.001f;
                }
                for (size_t index = 0; index < half; index++) {
                    float ramp = (static_cast<float>(index) - static_cast<float>(low)) / span;
                    if (ramp < 0.0f) {
                        ramp = 0.0f;
                    }
                    if (ramp > 1.0f) {
                        ramp = 1.0f;
                    }
                    freq[index] *= (1.0f - ramp) + ramp / yarn_factor;
                }
            }
        }
        cos_table.shape = {sequence, head_dim};
        sin_table.shape = {sequence, head_dim};
        cos_table.data.assign(sequence * head_dim, 0.0f);
        sin_table.data.assign(sequence * head_dim, 0.0f);
        cos_table.grad.clear();
        sin_table.grad.clear();
        cos_table.requires_grad = false;
        sin_table.requires_grad = false;
        for (size_t row = 0; row < sequence; row++) {
            for (size_t index = 0; index < half; index++) {
                float angle = static_cast<float>(row) * freq[index];
                float cos_value = std::cos(angle) * scale;
                float sin_value = std::sin(angle) * scale;
                cos_table.data[row * head_dim + index] = cos_value;
                cos_table.data[row * head_dim + index + half] = cos_value;
                sin_table.data[row * head_dim + index] = sin_value;
                sin_table.data[row * head_dim + index + half] = sin_value;
            }
        }
    }
}
