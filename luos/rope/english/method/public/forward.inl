namespace Gnik_luos {
    inline void Rope::forward(const Tensor& q, const Tensor& k) {
        if (q.shape.size() != 2 || k.shape.size() != 2 || cos_table.shape.size() != 2 || sin_table.shape != cos_table.shape) {
            throw std::runtime_error("Rope::forward => shape doesn't match");
        }
        size_t sequence = q.shape[0];
        size_t head_dim = cos_table.shape[1];
        if (sequence == 0 || head_dim == 0 || head_dim % 2 != 0 || q.shape[0] != sequence || k.shape[0] != sequence || cos_table.shape[0] != sequence) {
            throw std::runtime_error("Rope::forward => head dim is not even");
        }
        if (q.shape[1] == 0 || k.shape[1] == 0 || q.shape[1] % head_dim != 0 || k.shape[1] % head_dim != 0) {
            throw std::runtime_error("Rope::forward => shape doesn't match");
        }
        size_t half = head_dim / 2;
        size_t q_width = q.shape[1];
        size_t k_width = k.shape[1];
        size_t q_head = q_width / head_dim;
        size_t k_head = k_width / head_dim;
        q_result.shape = q.shape;
        k_result.shape = k.shape;
        q_result.data.assign(q.data.size(), 0.0f);
        k_result.data.assign(k.data.size(), 0.0f);
        q_result.grad.clear();
        k_result.grad.clear();
        q_result.requires_grad = false;
        k_result.requires_grad = false;
        for (size_t row = 0; row < sequence; row++) {
            for (size_t head = 0; head < q_head; head++) {
                for (size_t dim = 0; dim < head_dim; dim++) {
                    size_t local = row * head_dim + dim;
                    size_t offset = row * q_width + head * head_dim + dim;
                    float rotated = dim < half ? -q.data[offset + half] : q.data[offset - half];
                    q_result.data[offset] = q.data[offset] * cos_table.data[local] + rotated * sin_table.data[local];
                }
            }
            for (size_t head = 0; head < k_head; head++) {
                for (size_t dim = 0; dim < head_dim; dim++) {
                    size_t local = row * head_dim + dim;
                    size_t offset = row * k_width + head * head_dim + dim;
                    float rotated = dim < half ? -k.data[offset + half] : k.data[offset - half];
                    k_result.data[offset] = k.data[offset] * cos_table.data[local] + rotated * sin_table.data[local];
                }
            }
        }
    }
}
