namespace Gnik_luos {
    inline float dpo_loss(const std::vector<float>& ref_log_prob, const std::vector<float>& policy_log_prob, const std::vector<float>& mask, size_t sequence, float beta) {
        if (sequence == 0 || beta <= 0.0f || ref_log_prob.size() != policy_log_prob.size() || ref_log_prob.size() != mask.size() || ref_log_prob.size() % sequence != 0) {
            throw std::runtime_error("dpo_loss => shape doesn't match");
        }
        size_t batch = ref_log_prob.size() / sequence;
        if (batch == 0 || batch % 2 != 0) {
            throw std::runtime_error("dpo_loss => batch is not even");
        }
        size_t half = batch / 2;
        std::vector<float> ref_sum(batch, 0.0f);
        std::vector<float> policy_sum(batch, 0.0f);
        for (size_t row = 0; row < batch; row++) {
            for (size_t column = 0; column < sequence; column++) {
                float keep = mask[row * sequence + column];
                ref_sum[row] += ref_log_prob[row * sequence + column] * keep;
                policy_sum[row] += policy_log_prob[row * sequence + column] * keep;
            }
        }
        float loss = 0.0f;
        for (size_t row = 0; row < half; row++) {
            float policy_ratio = policy_sum[row] - policy_sum[half + row];
            float ref_ratio = ref_sum[row] - ref_sum[half + row];
            float logit = beta * (policy_ratio - ref_ratio);
            float soft = logit >= 0.0f
                ? std::log(1.0f + std::exp(-logit))
                : -logit + std::log(1.0f + std::exp(logit));
            loss += soft;
        }
        return loss / static_cast<float>(half);
    }
}
