namespace Gnik_luos {
    inline void Linear::forward(const Tensor& input) {
        Tensor& active = tied_weight == nullptr ? weight : *tied_weight;
        if (input.shape.size() != 2 || active.shape.size() != 2) {
            throw std::runtime_error("Linear::forward => shape rank is not 2");
        }
        size_t row_count = input.shape[0];
        size_t in_count = input.shape[1];
        size_t out_count = active.shape[0];
        if (active.shape[1] != in_count) {
            throw std::runtime_error("Linear::forward => in count doesn't match");
        }
        result.shape = {row_count, out_count};
        result.data.assign(row_count * out_count, 0.0f);
        result.grad.clear();
        result.requires_grad = false;
        for (size_t row = 0; row < row_count; row++) {
            for (size_t out = 0; out < out_count; out++) {
                float sum = 0.0f;
                for (size_t in = 0; in < in_count; in++) {
                    sum += input.data[row * in_count + in] * active.data[out * in_count + in];
                }
                result.data[row * out_count + out] = sum;
            }
        }
        if (adapted) {
            adapter.forward(input, result);
        }
    }
}
