namespace Gnik_luos {
    inline float& Tensor::at(size_t row, size_t column) {
        if (shape.size() != 2) {
            throw std::runtime_error("Tensor::at => shape rank is not 2");
        }
        size_t row_count = shape[0];
        size_t column_count = shape[1];
        if (row >= row_count || column >= column_count) {
            throw std::runtime_error("Tensor::at => index out of range");
        }
        return data[row * column_count + column];
    }
}
