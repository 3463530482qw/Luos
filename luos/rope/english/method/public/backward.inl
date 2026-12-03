namespace Gnik_luos {
    inline void Rope::backward(Tensor& q, Tensor& k) {
        if (q.shape.size() != 2 || k.shape.size() != 2 || q_result.shape != q.shape || k_result.shape != k.shape) {
            throw std::runtime_error("Rope::backward => shape doesn't match");
        }
        if (cos_table.shape.size() != 2 || sin_table.shape != cos_table.shape || q_result.grad.size() != q_result.data.size() || k_result.grad.size() != k_result.data.size()) {
            throw std::runtime_error("Rope::backward => result grad is missing");
        }
        size_t sequence = q.shape[0];
        size_t head_dim = cos_table.shape[1];
        if (sequence == 0 || head_dim == 0 || head_dim % 2 != 0 || cos_table.shape[0] != sequence || q.shape[0] != sequence || k.shape[0] != sequence) {
            throw std::runtime_error("Rope::backward => head dim is not even");
        }
        if (q.shape[1] % head_dim != 0 || k.shape[1] % head_dim != 0) {
            throw std::runtime_error("Rope::backward => shape doesn't match");
        }
        if (q.requires_grad && q.grad.size() != q.data.size()) {
            q.grad.assign(q.data.size(), 0.0f);
        }
        if (k.requires_grad && k.grad.size() != k.data.size()) {
            k.grad.assign(k.data.size(), 0.0f);
        }
        size_t half = head_dim / 2;
        size_t q_width = q.shape[1];
        size_t k_width = k.shape[1];
        size_t q_head = q_width / head_dim;
        size_t k_head = k_width / head_dim;
        for (size_t row = 0; row < sequence; row++) {
            for (size_t head = 0; head < q_head; head++) {
                for (size_t dim = 0; dim < half; dim++) {
                    size_t local_low = row * head_dim + dim;
                    size_t local_high = local_low + half;
                    size_t low = row * q_width + head * head_dim + dim;
                    size_t high = low + half;
                    if (q.requires_grad) {
                        q.grad[low] += q_result.grad[low] * cos_table.data[local_low] + q_result.grad[high] * sin_table.data[local_high];
                        q.grad[high] += q_result.grad[high] * cos_table.data[local_high] - q_result.grad[low] * sin_table.data[local_low];
                    }
                }
            }
            for (size_t head = 0; head < k_head; head++) {
                for (size_t dim = 0; dim < half; dim++) {
                    size_t local_low = row * head_dim + dim;
                    size_t local_high = local_low + half;
                    size_t low = row * k_width + head * head_dim + dim;
                    size_t high = low + half;
                    if (k.requires_grad) {
                        k.grad[low] += k_result.grad[low] * cos_table.data[local_low] + k_result.grad[high] * sin_table.data[local_high];
                        k.grad[high] += k_result.grad[high] * cos_table.data[local_high] - k_result.grad[low] * sin_table.data[local_low];
                    }
                }
            }
        }
    }
}
