namespace Gnik_luos {
    inline void Lora::forward(const Tensor& input, Tensor& result) {
        if (input.shape.size() != 2 || result.shape.size() != 2 || down.shape.size() != 2 || up.shape.size() != 2) {
            throw std::runtime_error("Lora::forward => shape rank is not 2");
        }
        size_t row_count = input.shape[0];
        size_t in_count = input.shape[1];
        size_t rank = down.shape[0];
        size_t out_count = up.shape[0];
        if (down.shape[1] != in_count || up.shape[1] != rank || result.shape[0] != row_count || result.shape[1] != out_count) {
            throw std::runtime_error("Lora::forward => shape doesn't match");
        }
        hidden.shape = {row_count, rank};
        hidden.data.assign(row_count * rank, 0.0f);
        hidden.grad.clear();
        for (size_t row = 0; row < row_count; row++) {
            for (size_t index = 0; index < rank; index++) {
                float sum = 0.0f;
                for (size_t in = 0; in < in_count; in++) {
                    sum += input.data[row * in_count + in] * down.data[index * in_count + in];
                }
                hidden.data[row * rank + index] = sum;
            }
            for (size_t out = 0; out < out_count; out++) {
                float sum = 0.0f;
                for (size_t index = 0; index < rank; index++) {
                    sum += hidden.data[row * rank + index] * up.data[out * rank + index];
                }
                result.data[row * out_count + out] += sum * scale;
            }
        }
    }
}
