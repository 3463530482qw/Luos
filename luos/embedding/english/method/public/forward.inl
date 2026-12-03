namespace Gnik_luos {
    inline void Embedding::forward(const std::vector<int>& id) {
        if (weight.shape.size() != 2 || id.empty()) {
            throw std::runtime_error("Embedding::forward => shape doesn't match");
        }
        size_t vocab = weight.shape[0];
        size_t hidden = weight.shape[1];
        token = id;
        result.shape = {id.size(), hidden};
        result.data.assign(id.size() * hidden, 0.0f);
        result.grad.clear();
        result.requires_grad = false;
        for (size_t row = 0; row < id.size(); row++) {
            int token_id = id[row];
            if (token_id < 0 || static_cast<size_t>(token_id) >= vocab) {
                throw std::runtime_error("Embedding::forward => token is out of range");
            }
            for (size_t dim = 0; dim < hidden; dim++) {
                result.data[row * hidden + dim] = weight.data[static_cast<size_t>(token_id) * hidden + dim];
            }
        }
    }
}
