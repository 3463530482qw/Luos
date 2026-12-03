namespace Gnik_luos {
    inline void Rope::backward(Tensor& q, Tensor& k) {
        if (q.shape.size() != 2 || k.shape != q.shape || q_result.shape != q.shape || k_result.shape != q.shape) {
            throw std::runtime_error("Rope::backward => shape doesn't match");
        }
        if (cos_table.shape != q.shape || sin_table.shape != q.shape || q_result.grad.size() != q_result.data.size() || k_result.grad.size() != k_result.data.size()) {
            throw std::runtime_error("Rope::backward => result grad is missing");
        }
        size_t sequence = q.shape[0];
        size_t head_dim = q.shape[1];
        if (head_dim == 0 || head_dim % 2 != 0) {
            throw std::runtime_error("Rope::backward => head dim is not even");
        }
        if (q.requires_grad && q.grad.size() != q.data.size()) {
            q.grad.assign(q.data.size(), 0.0f);
        }
        if (k.requires_grad && k.grad.size() != k.data.size()) {
            k.grad.assign(k.data.size(), 0.0f);
        }
        size_t half = head_dim / 2;
        for (size_t row = 0; row < sequence; row++) {
            for (size_t dim = 0; dim < half; dim++) {
                size_t low = row * head_dim + dim;
                size_t high = low + half;
                if (q.requires_grad) {
                    q.grad[low] += q_result.grad[low] * cos_table.data[low] + q_result.grad[high] * sin_table.data[high];
                    q.grad[high] += q_result.grad[high] * cos_table.data[high] - q_result.grad[low] * sin_table.data[low];
                }
                if (k.requires_grad) {
                    k.grad[low] += k_result.grad[low] * cos_table.data[low] + k_result.grad[high] * sin_table.data[high];
                    k.grad[high] += k_result.grad[high] * cos_table.data[high] - k_result.grad[low] * sin_table.data[low];
                }
            }
        }
    }
}
