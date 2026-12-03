namespace Gnik_luos {
    inline void Tensor_x::matmul_backward(Tensor& tr_a, Tensor& tr_b) {
        if (tr_a.shape.size() != 2 || tr_b.shape.size() != 2 || result.shape.size() != 2) {
            throw std::runtime_error("Tensor_x::matmul_backward => shape rank is not 2");
        }
        size_t row_count = tr_a.shape[0];
        size_t shared = tr_a.shape[1];
        size_t column_count = tr_b.shape[1];
        if (tr_b.shape[0] != shared || result.shape[0] != row_count || result.shape[1] != column_count) {
            throw std::runtime_error("Tensor_x::matmul_backward => shape doesn't match");
        }
        if (result.grad.size() != result.data.size()) {
            throw std::runtime_error("Tensor_x::matmul_backward => result grad is missing");
        }
        if (tr_a.requires_grad && tr_a.grad.size() != tr_a.data.size()) {
            tr_a.grad.assign(tr_a.data.size(), 0.0f);
        }
        if (tr_b.requires_grad && tr_b.grad.size() != tr_b.data.size()) {
            tr_b.grad.assign(tr_b.data.size(), 0.0f);
        }
        if (tr_a.requires_grad) {
            for (size_t row = 0; row < row_count; row++) {
                for (size_t index = 0; index < shared; index++) {
                    float sum = 0.0f;
                    for (size_t column = 0; column < column_count; column++) {
                        sum += result.grad[row * column_count + column] * tr_b.data[index * column_count + column];
                    }
                    tr_a.grad[row * shared + index] += sum;
                }
            }
        }
        if (tr_b.requires_grad) {
            for (size_t index = 0; index < shared; index++) {
                for (size_t column = 0; column < column_count; column++) {
                    float sum = 0.0f;
                    for (size_t row = 0; row < row_count; row++) {
                        sum += tr_a.data[row * shared + index] * result.grad[row * column_count + column];
                    }
                    tr_b.grad[index * column_count + column] += sum;
                }
            }
        }
    }
}
