namespace Gnik_luos {
    inline float learning_rate(int current_step, int total_steps, float lr, float warmup_ratio) {
        if (total_steps < 1) {
            throw std::runtime_error("learning_rate => total steps is empty");
        }
        int warmup = 0;
        if (warmup_ratio > 0.0f) {
            warmup = static_cast<int>(warmup_ratio * static_cast<float>(total_steps));
            if (warmup < 1) {
                warmup = 1;
            }
        }
        if (warmup > 0 && current_step <= warmup) {
            return lr * static_cast<float>(current_step) / static_cast<float>(warmup);
        }
        int span = total_steps - warmup;
        if (span < 1) {
            span = 1;
        }
        double angle = 3.14159265358979323846 * static_cast<double>(current_step - warmup) / static_cast<double>(span);
        return lr * static_cast<float>(0.1 + 0.45 * (1.0 + std::cos(angle)));
    }
}
