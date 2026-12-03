namespace Gnik_luos {
    inline void Tensor_x::matmul(const Tensor& tr_a, const Tensor& tr_b) {
        if (tr_a.shape.size() != 2 || tr_b.shape.size() != 2) {
            throw std::runtime_error("Tensor_x::matmul => shape rank is not 2");
        }
        size_t row_count = tr_a.shape[0];
        size_t shared = tr_a.shape[1];
        size_t column_count = tr_b.shape[1];
        if (tr_b.shape[0] != shared) {
            throw std::runtime_error("Tensor_x::matmul => inner size doesn't match");
        }
        result.shape = {row_count, column_count};
        result.data.assign(row_count * column_count, 0.0f);
        result.grad.clear();
        result.requires_grad = false;
        for (size_t row = 0; row < row_count; row++) {
            for (size_t column = 0; column < column_count; column++) {
                float sum = 0.0f;
                for (size_t index = 0; index < shared; index++) {
                    sum += tr_a.data[row * shared + index] * tr_b.data[index * column_count + column];
                }
                result.data[row * column_count + column] = sum;
            }
        }
    }
}
