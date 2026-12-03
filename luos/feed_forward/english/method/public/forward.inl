namespace Gnik_luos {
    inline void Feed_forward::forward(const Tensor& input) {
        gate.forward(input);
        up.forward(input);
        if (gate.result.shape != up.result.shape) {
            throw std::runtime_error("Feed_forward::forward => gate and up shape doesn't match");
        }
        hidden.shape = gate.result.shape;
        hidden.data.assign(gate.result.data.size(), 0.0f);
        hidden.grad.clear();
        hidden.requires_grad = true;
        for (size_t index = 0; index < gate.result.data.size(); index++) {
            float z = gate.result.data[index];
            float sigmoid = z >= 0.0f
                ? 1.0f / (1.0f + std::exp(-z))
                : std::exp(z) / (1.0f + std::exp(z));
            hidden.data[index] = z * sigmoid * up.result.data[index];
        }
        down.forward(hidden);
        result.shape = down.result.shape;
        result.data = down.result.data;
        result.grad.clear();
        result.requires_grad = false;
    }
}
