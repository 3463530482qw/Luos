namespace Gnik_luos {
    inline float grpo_loss(const std::vector<float>& new_log_prob, const std::vector<float>& old_log_prob, const std::vector<float>& ref_log_prob, const std::vector<float>& advantage, const std::vector<float>& mask, size_t sequence, float epsilon, float beta) {
        if (sequence == 0 || epsilon <= 0.0f || new_log_prob.empty() || new_log_prob.size() % sequence != 0 || old_log_prob.size() != new_log_prob.size() || ref_log_prob.size() != new_log_prob.size() || mask.size() != new_log_prob.size() || advantage.size() != new_log_prob.size() / sequence) {
            throw std::runtime_error("grpo_loss => shape doesn't match");
        }
        size_t batch = new_log_prob.size() / sequence;
        float loss = 0.0f;
        for (size_t row = 0; row < batch; row++) {
            float kept = 0.0f;
            float row_loss = 0.0f;
            for (size_t column = 0; column < sequence; column++) {
                size_t index = row * sequence + column;
                float keep = mask[index];
                kept += keep;
                float ratio = std::exp(new_log_prob[index] - old_log_prob[index]);
                float clipped = ratio;
                float low = 1.0f - epsilon;
                float high = 1.0f + epsilon;
                if (clipped < low) {
                    clipped = low;
                }
                if (clipped > high) {
                    clipped = high;
                }
                float raw = ratio * advantage[row];
                float limited = clipped * advantage[row];
                float chosen = raw < limited ? raw : limited;
                float ref_gap = ref_log_prob[index] - new_log_prob[index];
                float penalty = std::exp(ref_gap) - ref_gap - 1.0f;
                row_loss += (-(chosen - beta * penalty)) * keep;
            }
            if (kept < 1.0f) {
                kept = 1.0f;
            }
            loss += row_loss / kept;
        }
        return loss / static_cast<float>(batch);
    }
}
