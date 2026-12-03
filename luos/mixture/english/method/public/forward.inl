namespace Gnik_luos {
    inline void Mixture::forward(const Tensor& input) {
        if (input.shape.size() != 2 || expert.empty()) {
            throw std::runtime_error("Mixture::forward => shape doesn't match");
        }
        size_t sequence = input.shape[0];
        size_t hidden_count = input.shape[1];
        if (sequence == 0 || hidden_count == 0) {
            throw std::runtime_error("Mixture::forward => shape doesn't match");
        }
        gate.forward(input);
        if (gate.result.shape[1] != expert_count) {
            throw std::runtime_error("Mixture::forward => expert count doesn't match");
        }
        score.shape = gate.result.shape;
        score.data.assign(gate.result.data.size(), 0.0f);
        score.grad.clear();
        for (size_t row = 0; row < sequence; row++) {
            float max_logit = gate.result.data[row * expert_count];
            for (size_t index = 1; index < expert_count; index++) {
                float logit = gate.result.data[row * expert_count + index];
                if (logit > max_logit) {
                    max_logit = logit;
                }
            }
            float sum = 0.0f;
            for (size_t index = 0; index < expert_count; index++) {
                float value = std::exp(gate.result.data[row * expert_count + index] - max_logit);
                score.data[row * expert_count + index] = value;
                sum += value;
            }
            for (size_t index = 0; index < expert_count; index++) {
                score.data[row * expert_count + index] /= sum;
            }
        }
        choice.assign(sequence * top_count, 0);
        mix.assign(sequence * top_count, 0.0f);
        for (size_t row = 0; row < sequence; row++) {
            std::vector<int> used(expert_count, 0);
            for (size_t slot = 0; slot < top_count; slot++) {
                int best = -1;
                for (size_t index = 0; index < expert_count; index++) {
                    if (used[index] != 0) {
                        continue;
                    }
                    if (best < 0 || score.data[row * expert_count + index] > score.data[row * expert_count + static_cast<size_t>(best)]) {
                        best = static_cast<int>(index);
                    }
                }
                used[static_cast<size_t>(best)] = 1;
                choice[row * top_count + slot] = best;
                mix[row * top_count + slot] = score.data[row * expert_count + static_cast<size_t>(best)];
            }
            if (top_count == 1) {
                mix[row] = 1.0f;
            } else {
                float sum = 0.0f;
                for (size_t slot = 0; slot < top_count; slot++) {
                    sum += mix[row * top_count + slot];
                }
                for (size_t slot = 0; slot < top_count; slot++) {
                    mix[row * top_count + slot] /= sum;
                }
            }
        }
        std::vector<float> load(expert_count, 0.0f);
        std::vector<float> mean(expert_count, 0.0f);
        for (size_t row = 0; row < sequence; row++) {
            for (size_t index = 0; index < expert_count; index++) {
                mean[index] += score.data[row * expert_count + index];
            }
            for (size_t slot = 0; slot < top_count; slot++) {
                load[static_cast<size_t>(choice[row * top_count + slot])] += 1.0f;
            }
        }
        aux_loss = 0.0f;
        float picked = static_cast<float>(sequence * top_count);
        for (size_t index = 0; index < expert_count; index++) {
            load[index] /= picked;
            mean[index] /= static_cast<float>(sequence);
            aux_loss += load[index] * mean[index];
        }
        aux_loss *= static_cast<float>(expert_count) * aux_coef;
        result.shape = input.shape;
        result.data.assign(input.data.size(), 0.0f);
        result.grad.clear();
        result.requires_grad = false;
        for (size_t index = 0; index < expert.size(); index++) {
            expert[index].forward(input);
            for (size_t row = 0; row < sequence; row++) {
                for (size_t slot = 0; slot < top_count; slot++) {
                    if (choice[row * top_count + slot] != static_cast<int>(index)) {
                        continue;
                    }
                    float weight = mix[row * top_count + slot];
                    for (size_t column = 0; column < hidden_count; column++) {
                        result.data[row * hidden_count + column] += weight * expert[index].result.data[row * hidden_count + column];
                    }
                }
            }
        }
    }
}
