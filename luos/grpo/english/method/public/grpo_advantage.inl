namespace Gnik_luos {
    inline std::vector<float> grpo_advantage(const std::vector<float>& reward, size_t group) {
        if (group == 0 || reward.empty() || reward.size() % group != 0) {
            throw std::runtime_error("grpo_advantage => group doesn't match");
        }
        std::vector<float> advantage(reward.size(), 0.0f);
        size_t batch = reward.size() / group;
        for (size_t sample = 0; sample < batch; sample++) {
            float mean = 0.0f;
            for (size_t index = 0; index < group; index++) {
                mean += reward[sample * group + index];
            }
            mean /= static_cast<float>(group);
            float variance = 0.0f;
            for (size_t index = 0; index < group; index++) {
                float gap = reward[sample * group + index] - mean;
                variance += gap * gap;
            }
            variance /= static_cast<float>(group);
            float scale = std::sqrt(variance) + 1.0e-4f;
            for (size_t index = 0; index < group; index++) {
                advantage[sample * group + index] = (reward[sample * group + index] - mean) / scale;
            }
        }
        return advantage;
    }
}
