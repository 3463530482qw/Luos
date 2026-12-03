namespace Gnik_luos {
    inline void Feed_forward::backward(Tensor& input) {
        if (result.grad.size() != result.data.size() || down.result.shape != result.shape) {
            throw std::runtime_error("Feed_forward::backward => result grad is missing");
        }
        down.result.grad = result.grad;
        hidden.requires_grad = true;
        down.backward(hidden);
        gate.result.grad.assign(gate.result.data.size(), 0.0f);
        up.result.grad.assign(up.result.data.size(), 0.0f);
        for (size_t index = 0; index < hidden.grad.size(); index++) {
            float z = gate.result.data[index];
            float sigmoid = z >= 0.0f
                ? 1.0f / (1.0f + std::exp(-z))
                : std::exp(z) / (1.0f + std::exp(z));
            float activated = z * sigmoid;
            float silu_grad = sigmoid * (1.0f + z * (1.0f - sigmoid));
            gate.result.grad[index] = hidden.grad[index] * up.result.data[index] * silu_grad;
            up.result.grad[index] = hidden.grad[index] * activated;
        }
        gate.backward(input);
        up.backward(input);
    }
}
