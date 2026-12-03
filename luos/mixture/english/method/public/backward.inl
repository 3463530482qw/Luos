namespace Gnik_luos {
    inline void Mixture::backward(Tensor& input) {
        if (result.grad.size() != result.data.size() || score.shape.size() != 2 || expert.empty()) {
            throw std::runtime_error("Mixture::backward => result grad is missing");
        }
        size_t sequence = input.shape[0];
        size_t hidden_count = input.shape[1];
        if (choice.size() != sequence * top_count) {
            throw std::runtime_error("Mixture::backward => choice is missing");
        }
        for (size_t index = 0; index < expert.size(); index++) {
            expert[index].result.grad.assign(expert[index].result.data.size(), 0.0f);
            for (size_t row = 0; row < sequence; row++) {
                for (size_t slot = 0; slot < top_count; slot++) {
                    if (choice[row * top_count + slot] != static_cast<int>(index)) {
                        continue;
                    }
                    float weight = mix[row * top_count + slot];
                    for (size_t column = 0; column < hidden_count; column++) {
                        expert[index].result.grad[row * hidden_count + column] += weight * result.grad[row * hidden_count + column];
                    }
                }
            }
            expert[index].backward(input);
        }
        std::vector<float> route(score.data.size(), 0.0f);
        std::vector<float> balance(score.data.size(), 0.0f);
        std::vector<float> load(expert_count, 0.0f);
        for (size_t row = 0; row < sequence; row++) {
            for (size_t slot = 0; slot < top_count; slot++) {
                load[static_cast<size_t>(choice[row * top_count + slot])] += 1.0f;
            }
        }
        float picked = static_cast<float>(sequence * top_count);
        for (float& value : load) {
            value /= picked;
        }
        for (size_t row = 0; row < sequence; row++) {
            for (size_t index = 0; index < expert_count; index++) {
                balance[row * expert_count + index] = load[index] * static_cast<float>(expert_count) * aux_coef / static_cast<float>(sequence);
            }
            if (top_count == 1) {
                int picked_expert = choice[row];
                float dot = 0.0f;
                for (size_t column = 0; column < hidden_count; column++) {
                    dot += result.grad[row * hidden_count + column] * expert[static_cast<size_t>(picked_expert)].result.data[row * hidden_count + column];
                }
                route[row * expert_count + static_cast<size_t>(picked_expert)] = dot;
            } else {
                float sum = 0.0f;
                std::vector<float> direct(top_count, 0.0f);
                for (size_t slot = 0; slot < top_count; slot++) {
                    int picked_expert = choice[row * top_count + slot];
                    float dot = 0.0f;
                    for (size_t column = 0; column < hidden_count; column++) {
                        dot += result.grad[row * hidden_count + column] * expert[static_cast<size_t>(picked_expert)].result.data[row * hidden_count + column];
                    }
                    direct[slot] = dot;
                    sum += mix[row * top_count + slot];
                }
                float mixed = 0.0f;
                for (size_t slot = 0; slot < top_count; slot++) {
                    mixed += mix[row * top_count + slot] * direct[slot];
                }
                for (size_t slot = 0; slot < top_count; slot++) {
                    int picked_expert = choice[row * top_count + slot];
                    route[row * expert_count + static_cast<size_t>(picked_expert)] = (direct[slot] - mixed) / sum;
                }
            }
        }
        auto write_logit = [&](const std::vector<float>& score_grad) {
            gate.result.grad.assign(gate.result.data.size(), 0.0f);
            for (size_t row = 0; row < sequence; row++) {
                float dot = 0.0f;
                for (size_t index = 0; index < expert_count; index++) {
                    dot += score.data[row * expert_count + index] * score_grad[row * expert_count + index];
                }
                for (size_t index = 0; index < expert_count; index++) {
                    float value = score.data[row * expert_count + index];
                    gate.result.grad[row * expert_count + index] = value * (score_grad[row * expert_count + index] - dot);
                }
            }
        };
        bool keep = input.requires_grad;
        input.requires_grad = top_count > 1 && keep;
        write_logit(route);
        gate.backward(input);
        input.requires_grad = keep;
        write_logit(balance);
        gate.backward(input);
    }
}
