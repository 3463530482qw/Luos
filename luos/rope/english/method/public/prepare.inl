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
                float cos_value = std::cos(angle);
                float sin_value = std::sin(angle);
                cos_table.data[row * head_dim + index] = cos_value;
                cos_table.data[row * head_dim + index + half] = cos_value;
                sin_table.data[row * head_dim + index] = sin_value;
                sin_table.data[row * head_dim + index + half] = sin_value;
            }
        }
    }
}
