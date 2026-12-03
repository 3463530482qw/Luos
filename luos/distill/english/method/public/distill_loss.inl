namespace Gnik_luos {
    inline float distill_loss(const std::vector<float>& student, const std::vector<float>& teacher, size_t vocab, float temperature) {
        if (vocab == 0 || temperature <= 0.0f || student.size() != teacher.size() || student.size() % vocab != 0) {
            throw std::runtime_error("distill_loss => shape doesn't match");
        }
        size_t batch = student.size() / vocab;
        if (batch == 0) {
            return 0.0f;
        }
        float total = 0.0f;
        for (size_t row = 0; row < batch; row++) {
            float student_max = student[row * vocab] / temperature;
            float teacher_max = teacher[row * vocab] / temperature;
            for (size_t index = 1; index < vocab; index++) {
                float student_logit = student[row * vocab + index] / temperature;
                float teacher_logit = teacher[row * vocab + index] / temperature;
                if (student_logit > student_max) {
                    student_max = student_logit;
                }
                if (teacher_logit > teacher_max) {
                    teacher_max = teacher_logit;
                }
            }
            float student_sum = 0.0f;
            float teacher_sum = 0.0f;
            for (size_t index = 0; index < vocab; index++) {
                student_sum += std::exp(student[row * vocab + index] / temperature - student_max);
                teacher_sum += std::exp(teacher[row * vocab + index] / temperature - teacher_max);
            }
            for (size_t index = 0; index < vocab; index++) {
                float teacher_prob = std::exp(teacher[row * vocab + index] / temperature - teacher_max) / teacher_sum;
                float student_log = student[row * vocab + index] / temperature - student_max - std::log(student_sum);
                float teacher_log = teacher[row * vocab + index] / temperature - teacher_max - std::log(teacher_sum);
                if (teacher_prob > 0.0f) {
                    total += teacher_prob * (teacher_log - student_log);
                }
            }
        }
        return temperature * temperature * total / static_cast<float>(batch);
    }
}
