namespace Gnik_luos {
    inline void Attention::backward(Tensor& q, Tensor& k, Tensor& v) {
        if (q.shape.size() != 2 || k.shape != q.shape || v.shape != q.shape || result.shape != q.shape) {
            throw std::runtime_error("Attention::backward => shape doesn't match");
        }
        size_t sequence = q.shape[0];
        size_t head_dim = q.shape[1];
        if (sequence == 0 || head_dim == 0 || prob.shape.size() != 2 || prob.shape[0] != sequence || prob.shape[1] != sequence || result.grad.size() != result.data.size()) {
            throw std::runtime_error("Attention::backward => result grad is missing");
        }
        if (q.requires_grad && q.grad.size() != q.data.size()) {
            q.grad.assign(q.data.size(), 0.0f);
        }
        if (k.requires_grad && k.grad.size() != k.data.size()) {
            k.grad.assign(k.data.size(), 0.0f);
        }
        if (v.requires_grad && v.grad.size() != v.data.size()) {
            v.grad.assign(v.data.size(), 0.0f);
        }
        float scale = 1.0f / std::sqrt(static_cast<float>(head_dim));
        std::vector<float> score_grad(sequence, 0.0f);
        for (size_t row = 0; row < sequence; row++) {
            float sum_term = 0.0f;
            for (size_t column = 0; column <= row; column++) {
                float dot = 0.0f;
                for (size_t dim = 0; dim < head_dim; dim++) {
                    dot += result.grad[row * head_dim + dim] * v.data[column * head_dim + dim];
                }
                sum_term += prob.data[row * sequence + column] * dot;
            }
            for (size_t column = 0; column <= row; column++) {
                float dot = 0.0f;
                for (size_t dim = 0; dim < head_dim; dim++) {
                    dot += result.grad[row * head_dim + dim] * v.data[column * head_dim + dim];
                }
                score_grad[column] = prob.data[row * sequence + column] * (dot - sum_term);
            }
            if (v.requires_grad) {
                for (size_t column = 0; column <= row; column++) {
                    for (size_t dim = 0; dim < head_dim; dim++) {
                        v.grad[column * head_dim + dim] += prob.data[row * sequence + column] * result.grad[row * head_dim + dim];
                    }
                }
            }
            if (q.requires_grad) {
                for (size_t dim = 0; dim < head_dim; dim++) {
                    float sum = 0.0f;
                    for (size_t column = 0; column <= row; column++) {
                        sum += score_grad[column] * scale * k.data[column * head_dim + dim];
                    }
                    q.grad[row * head_dim + dim] += sum;
                }
            }
            if (k.requires_grad) {
                for (size_t column = 0; column <= row; column++) {
                    for (size_t dim = 0; dim < head_dim; dim++) {
                        k.grad[column * head_dim + dim] += score_grad[column] * scale * q.data[row * head_dim + dim];
                    }
                }
            }
        }
    }
}
