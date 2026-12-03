namespace Gnik_luos {
    inline void Tensor::reshape(size_t count) {
        shape = {count};
        data.assign(count, 0.0f);
        grad.clear();
        requires_grad = false;
    }

    inline void Tensor::reshape(size_t row_count, size_t column_count) {
        shape = {row_count, column_count};
        data.assign(row_count * column_count, 0.0f);
        grad.clear();
        requires_grad = false;
    }
}
