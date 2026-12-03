namespace Gnik_luos {
    inline void Attention::forward(const Tensor& q, const Tensor& k, const Tensor& v) {
        if (q.shape.size() != 2 || k.shape.size() != 2 || v.shape.size() != 2) {
            throw std::runtime_error("Attention::forward => shape rank is not 2");
        }
        size_t sequence = q.shape[0];
        size_t head_dim = q.shape[1];
        if (sequence == 0 || head_dim == 0 || k.shape[0] != sequence || v.shape[0] != sequence || k.shape[1] != head_dim || v.shape[1] != head_dim) {
            throw std::runtime_error("Attention::forward => shape doesn't match");
        }
        float scale = 1.0f / std::sqrt(static_cast<float>(head_dim));
        result.shape = {sequence, head_dim};
        result.data.assign(sequence * head_dim, 0.0f);
        result.grad.clear();
        result.requires_grad = false;
        prob.shape = {sequence, sequence};
        prob.data.assign(sequence * sequence, 0.0f);
        prob.grad.clear();
        std::vector<float> row_score(sequence, 0.0f);
        for (size_t row = 0; row < sequence; row++) {
            float max_score = 0.0f;
            for (size_t column = 0; column <= row; column++) {
                float score = 0.0f;
                for (size_t dim = 0; dim < head_dim; dim++) {
                    score += q.data[row * head_dim + dim] * k.data[column * head_dim + dim];
                }
                score *= scale;
                row_score[column] = score;
                if (column == 0 || score > max_score) {
                    max_score = score;
                }
            }
            float sum_exp = 0.0f;
            for (size_t column = 0; column <= row; column++) {
                float value = std::exp(row_score[column] - max_score);
                prob.data[row * sequence + column] = value;
                sum_exp += value;
            }
            for (size_t column = 0; column <= row; column++) {
                prob.data[row * sequence + column] /= sum_exp;
            }
            for (size_t dim = 0; dim < head_dim; dim++) {
                float sum = 0.0f;
                for (size_t column = 0; column <= row; column++) {
                    sum += prob.data[row * sequence + column] * v.data[column * head_dim + dim];
                }
                result.data[row * head_dim + dim] = sum;
            }
        }
    }
}
