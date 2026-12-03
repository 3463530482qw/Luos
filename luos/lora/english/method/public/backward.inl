namespace Gnik_luos {
    inline void Lora::backward(Tensor& input, const Tensor& result) {
        if (input.shape.size() != 2 || result.grad.size() != result.data.size() || hidden.data.empty()) {
            throw std::runtime_error("Lora::backward => result grad is missing");
        }
        size_t row_count = input.shape[0];
        size_t in_count = input.shape[1];
        size_t rank = down.shape[0];
        size_t out_count = up.shape[0];
        if (down.requires_grad && down.grad.size() != down.data.size()) {
            down.grad.assign(down.data.size(), 0.0f);
        }
        if (up.requires_grad && up.grad.size() != up.data.size()) {
            up.grad.assign(up.data.size(), 0.0f);
        }
        hidden.grad.assign(hidden.data.size(), 0.0f);
        for (size_t row = 0; row < row_count; row++) {
            for (size_t index = 0; index < rank; index++) {
                float sum = 0.0f;
                for (size_t out = 0; out < out_count; out++) {
                    sum += result.grad[row * out_count + out] * up.data[out * rank + index];
                }
                hidden.grad[row * rank + index] = sum * scale;
            }
        }
        if (up.requires_grad) {
            for (size_t out = 0; out < out_count; out++) {
                for (size_t index = 0; index < rank; index++) {
                    float sum = 0.0f;
                    for (size_t row = 0; row < row_count; row++) {
                        sum += hidden.data[row * rank + index] * result.grad[row * out_count + out];
                    }
                    up.grad[out * rank + index] += sum * scale;
                }
            }
        }
        if (input.requires_grad && input.grad.size() != input.data.size()) {
            input.grad.assign(input.data.size(), 0.0f);
        }
        if (input.requires_grad) {
            for (size_t row = 0; row < row_count; row++) {
                for (size_t in = 0; in < in_count; in++) {
                    float sum = 0.0f;
                    for (size_t index = 0; index < rank; index++) {
                        sum += hidden.grad[row * rank + index] * down.data[index * in_count + in];
                    }
                    input.grad[row * in_count + in] += sum;
                }
            }
        }
        if (down.requires_grad) {
            for (size_t index = 0; index < rank; index++) {
                for (size_t in = 0; in < in_count; in++) {
                    float sum = 0.0f;
                    for (size_t row = 0; row < row_count; row++) {
                        sum += input.data[row * in_count + in] * hidden.grad[row * rank + index];
                    }
                    down.grad[index * in_count + in] += sum;
                }
            }
        }
    }
}
