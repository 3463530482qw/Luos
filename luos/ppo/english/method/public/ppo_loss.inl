namespace Gnik_luos {
    inline float ppo_loss(const std::vector<float>& new_log_prob, const std::vector<float>& old_log_prob, const std::vector<float>& ref_log_prob, const std::vector<float>& advantage, const std::vector<float>& value, const std::vector<float>& old_value, const std::vector<float>& returns, const std::vector<float>& mask, float clip_epsilon, float clip_value, float kl_coef, float value_coef) {
        size_t count = new_log_prob.size();
        if (count == 0 || clip_epsilon <= 0.0f || clip_value < 0.0f || old_log_prob.size() != count || ref_log_prob.size() != count || advantage.size() != count || value.size() != count || old_value.size() != count || returns.size() != count || mask.size() != count) {
            throw std::runtime_error("ppo_loss => shape doesn't match");
        }
        float mask_sum = 0.0f;
        float policy = 0.0f;
        float penalty = 0.0f;
        float critic = 0.0f;
        for (size_t index = 0; index < count; index++) {
            float keep = mask[index];
            mask_sum += keep;
            float ratio = std::exp(new_log_prob[index] - old_log_prob[index]);
            float clipped = ratio;
            float low = 1.0f - clip_epsilon;
            float high = 1.0f + clip_epsilon;
            if (clipped < low) {
                clipped = low;
            }
            if (clipped > high) {
                clipped = high;
            }
            float raw = -advantage[index] * ratio;
            float limited = -advantage[index] * clipped;
            policy += (raw > limited ? raw : limited) * keep;
            float ref_gap = ref_log_prob[index] - new_log_prob[index];
            penalty += (std::exp(ref_gap) - ref_gap - 1.0f) * keep;
            float raw_value = value[index];
            float limited_value = raw_value;
            float value_low = old_value[index] - clip_value;
            float value_high = old_value[index] + clip_value;
            if (limited_value < value_low) {
                limited_value = value_low;
            }
            if (limited_value > value_high) {
                limited_value = value_high;
            }
            float raw_error = raw_value - returns[index];
            float limited_error = limited_value - returns[index];
            float raw_square = raw_error * raw_error;
            float limited_square = limited_error * limited_error;
            critic += (raw_square > limited_square ? raw_square : limited_square) * keep;
        }
        if (mask_sum < 1.0f) {
            mask_sum = 1.0f;
        }
        return policy / mask_sum + kl_coef * penalty / mask_sum + value_coef * 0.5f * critic / mask_sum;
    }
}
