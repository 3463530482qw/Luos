namespace Gnik_luos {
    inline void Linear::backward(Tensor& input) {
        Tensor& active = tied_weight == nullptr ? weight : *tied_weight;
        if (input.shape.size() != 2 || active.shape.size() != 2 || result.shape.size() != 2) {
            throw std::runtime_error("Linear::backward => shape rank is not 2");
        }
        size_t row_count = input.shape[0];
        size_t in_count = input.shape[1];
        size_t out_count = active.shape[0];
        if (active.shape[1] != in_count || result.shape[0] != row_count || result.shape[1] != out_count) {
            throw std::runtime_error("Linear::backward => shape doesn't match");
        }
        if (result.grad.size() != result.data.size()) {
            throw std::runtime_error("Linear::backward => result grad is missing");
        }
        if (input.requires_grad && input.grad.size() != input.data.size()) {
            input.grad.assign(input.data.size(), 0.0f);
        }
        if (active.requires_grad && active.grad.size() != active.data.size()) {
            active.grad.assign(active.data.size(), 0.0f);
        }
        if (input.requires_grad) {
            for (size_t row = 0; row < row_count; row++) {
                for (size_t in = 0; in < in_count; in++) {
                    float sum = 0.0f;
                    for (size_t out = 0; out < out_count; out++) {
                        sum += result.grad[row * out_count + out] * active.data[out * in_count + in];
                    }
                    input.grad[row * in_count + in] += sum;
                }
            }
        }
        if (active.requires_grad) {
            for (size_t out = 0; out < out_count; out++) {
                for (size_t in = 0; in < in_count; in++) {
                    float sum = 0.0f;
                    for (size_t row = 0; row < row_count; row++) {
                        sum += input.data[row * in_count + in] * result.grad[row * out_count + out];
                    }
                    active.grad[out * in_count + in] += sum;
                }
            }
        }
        if (adapted) {
            adapter.backward(input, result);
        }
    }
}
