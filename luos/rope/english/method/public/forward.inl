namespace Gnik_luos {
    inline void Rope::forward(const Tensor& q, const Tensor& k) {
        if (q.shape.size() != 2 || k.shape != q.shape || cos_table.shape != q.shape || sin_table.shape != q.shape) {
            throw std::runtime_error("Rope::forward => shape doesn't match");
        }
        size_t sequence = q.shape[0];
        size_t head_dim = q.shape[1];
        if (head_dim == 0 || head_dim % 2 != 0) {
            throw std::runtime_error("Rope::forward => head dim is not even");
        }
        size_t half = head_dim / 2;
        q_result.shape = q.shape;
        k_result.shape = k.shape;
        q_result.data.assign(q.data.size(), 0.0f);
        k_result.data.assign(k.data.size(), 0.0f);
        q_result.grad.clear();
        k_result.grad.clear();
        q_result.requires_grad = false;
        k_result.requires_grad = false;
        for (size_t row = 0; row < sequence; row++) {
            for (size_t dim = 0; dim < head_dim; dim++) {
                size_t offset = row * head_dim + dim;
                float q_rotated = dim < half ? -q.data[offset + half] : q.data[offset - half];
                float k_rotated = dim < half ? -k.data[offset + half] : k.data[offset - half];
                q_result.data[offset] = q.data[offset] * cos_table.data[offset] + q_rotated * sin_table.data[offset];
                k_result.data[offset] = k.data[offset] * cos_table.data[offset] + k_rotated * sin_table.data[offset];
            }
        }
    }
}
