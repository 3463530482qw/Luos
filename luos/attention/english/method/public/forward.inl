namespace Gnik_luos {
    inline void Attention::forward(const Tensor& q, const Tensor& k, const Tensor& v) {
        if (q.shape.size() != 2 || k.shape.size() != 2 || v.shape.size() != 2) {
            throw std::runtime_error("Attention::forward => shape rank is not 2");
        }
        if (head_count == 0 || kv_count == 0 || head_count % kv_count != 0 || q.shape[1] == 0 || q.shape[1] % head_count != 0) {
            throw std::runtime_error("Attention::forward => head count doesn't match");
        }
        size_t sequence = q.shape[0];
        size_t head_dim = q.shape[1] / head_count;
        size_t repeat = head_count / kv_count;
        if (sequence == 0 || k.shape[0] != sequence || v.shape[0] != sequence || k.shape[1] != kv_count * head_dim || v.shape != k.shape) {
            throw std::runtime_error("Attention::forward => shape doesn't match");
        }
        float scale = 1.0f / std::sqrt(static_cast<float>(head_dim));
        size_t q_width = q.shape[1];
        size_t k_width = k.shape[1];
        result.shape = q.shape;
        result.data.assign(q.data.size(), 0.0f);
        result.grad.clear();
        result.requires_grad = false;
        prob.shape = {head_count * sequence, sequence};
        prob.data.assign(head_count * sequence * sequence, 0.0f);
        prob.grad.clear();
        std::vector<float> row_score(sequence, 0.0f);
        for (size_t head = 0; head < head_count; head++) {
            size_t kv_head = head / repeat;
            for (size_t row = 0; row < sequence; row++) {
                size_t q_row = row * q_width + head * head_dim;
                float max_score = 0.0f;
                for (size_t column = 0; column <= row; column++) {
                    size_t k_row = column * k_width + kv_head * head_dim;
                    float score = 0.0f;
                    for (size_t dim = 0; dim < head_dim; dim++) {
                        score += q.data[q_row + dim] * k.data[k_row + dim];
                    }
                    score *= scale;
                    row_score[column] = score;
                    if (column == 0 || score > max_score) {
                        max_score = score;
                    }
                }
                float sum_exp = 0.0f;
                size_t prob_row = head * sequence + row;
                for (size_t column = 0; column <= row; column++) {
                    float value = std::exp(row_score[column] - max_score);
                    prob.data[prob_row * sequence + column] = value;
                    sum_exp += value;
                }
                for (size_t column = 0; column <= row; column++) {
                    prob.data[prob_row * sequence + column] /= sum_exp;
                }
                for (size_t dim = 0; dim < head_dim; dim++) {
                    float sum = 0.0f;
                    for (size_t column = 0; column <= row; column++) {
                        size_t v_row = column * k_width + kv_head * head_dim;
                        sum += prob.data[prob_row * sequence + column] * v.data[v_row + dim];
                    }
                    result.data[q_row + dim] = sum;
                }
            }
        }
    }
}
