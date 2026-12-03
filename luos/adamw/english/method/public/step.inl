namespace Gnik_luos {
    inline void Adamw::step() {
        step_count += 1;
        beta1_power *= beta1;
        beta2_power *= beta2;
        float correct1 = 1.0f - beta1_power;
        float correct2 = 1.0f - beta2_power;
        if (correct1 == 0.0f || correct2 == 0.0f) {
            throw std::runtime_error("Adamw::step => beta correction is zero");
        }
        for (size_t index = 0; index < parameter.size(); index++) {
            Tensor& value = *parameter[index];
            if (!value.requires_grad) {
                continue;
            }
            if (value.grad.size() != value.data.size() || moment[index].size() != value.data.size()) {
                throw std::runtime_error("Adamw::step => grad is missing");
            }
            for (size_t dim = 0; dim < value.data.size(); dim++) {
                float grad = value.grad[dim];
                moment[index][dim] = beta1 * moment[index][dim] + (1.0f - beta1) * grad;
                velocity[index][dim] = beta2 * velocity[index][dim] + (1.0f - beta2) * grad * grad;
                float first = moment[index][dim] / correct1;
                float second = velocity[index][dim] / correct2;
                float before = value.data[dim];
                value.data[dim] = before - learning_rate * first / (std::sqrt(second) + eps) - learning_rate * weight_decay * before;
            }
        }
    }
}
