namespace Gnik_luos {
    inline void Embedding::backward() {
        if (weight.shape.size() != 2 || result.shape.size() != 2 || token.size() != result.shape[0] || result.grad.size() != result.data.size()) {
            throw std::runtime_error("Embedding::backward => result grad is missing");
        }
        if (!weight.requires_grad) {
            return;
        }
        if (weight.grad.size() != weight.data.size()) {
            weight.grad.assign(weight.data.size(), 0.0f);
        }
        size_t hidden = weight.shape[1];
        for (size_t row = 0; row < token.size(); row++) {
            size_t token_id = static_cast<size_t>(token[row]);
            for (size_t dim = 0; dim < hidden; dim++) {
                weight.grad[token_id * hidden + dim] += result.grad[row * hidden + dim];
            }
        }
    }
}
