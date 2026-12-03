namespace Gnik_luos {
    inline void Attention::backward(Tensor& q, Tensor& k, Tensor& v) {
        if (q.shape.size() != 2 || v.shape != k.shape || result.shape != q.shape) {
            throw std::runtime_error("Attention::backward => shape doesn't match");
        }
        if (head_count == 0 || kv_count == 0 || head_count % kv_count != 0 || q.shape[1] == 0 || q.shape[1] % head_count != 0) {
            throw std::runtime_error("Attention::backward => head count doesn't match");
        }
        size_t sequence = q.shape[0];
        size_t head_dim = q.shape[1] / head_count;
        size_t repeat = head_count / kv_count;
        if (sequence == 0 || k.shape[0] != sequence || k.shape[1] != kv_count * head_dim || prob.shape.size() != 2 || prob.shape[0] != head_count * sequence || prob.shape[1] != sequence || result.grad.size() != result.data.size()) {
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
        size_t q_width = q.shape[1];
        size_t k_width = k.shape[1];
        std::vector<float> score_grad(sequence, 0.0f);
        for (size_t head = 0; head < head_count; head++) {
            size_t kv_head = head / repeat;
            for (size_t row = 0; row < sequence; row++) {
                size_t q_row = row * q_width + head * head_dim;
                size_t prob_row = head * sequence + row;
                float sum_term = 0.0f;
                for (size_t column = 0; column <= row; column++) {
                    size_t v_row = column * k_width + kv_head * head_dim;
                    float dot = 0.0f;
                    for (size_t dim = 0; dim < head_dim; dim++) {
                        dot += result.grad[q_row + dim] * v.data[v_row + dim];
                    }
                    sum_term += prob.data[prob_row * sequence + column] * dot;
                }
                for (size_t column = 0; column <= row; column++) {
                    size_t v_row = column * k_width + kv_head * head_dim;
                    float dot = 0.0f;
                    for (size_t dim = 0; dim < head_dim; dim++) {
                        dot += result.grad[q_row + dim] * v.data[v_row + dim];
                    }
                    score_grad[column] = prob.data[prob_row * sequence + column] * (dot - sum_term);
                }
                if (v.requires_grad) {
                    for (size_t column = 0; column <= row; column++) {
                        size_t v_row = column * k_width + kv_head * head_dim;
                        for (size_t dim = 0; dim < head_dim; dim++) {
                            v.grad[v_row + dim] += prob.data[prob_row * sequence + column] * result.grad[q_row + dim];
                        }
                    }
                }
                if (q.requires_grad) {
                    for (size_t dim = 0; dim < head_dim; dim++) {
                        float sum = 0.0f;
                        for (size_t column = 0; column <= row; column++) {
                            size_t k_row = column * k_width + kv_head * head_dim;
                            sum += score_grad[column] * scale * k.data[k_row + dim];
                        }
                        q.grad[q_row + dim] += sum;
                    }
                }
                if (k.requires_grad) {
                    for (size_t column = 0; column <= row; column++) {
                        size_t k_row = column * k_width + kv_head * head_dim;
                        for (size_t dim = 0; dim < head_dim; dim++) {
                            k.grad[k_row + dim] += score_grad[column] * scale * q.data[q_row + dim];
                        }
                    }
                }
            }
        }
    }
}
