namespace Gnik_luos {
    inline void Tensor_x::add_backward(Tensor& tr_a, Tensor& tr_b) {
        if (tr_a.shape != result.shape || tr_b.shape != result.shape) {
            throw std::runtime_error("Tensor_x::add_backward => shape doesn't match");
        }
        if (result.grad.size() != result.data.size()) {
            throw std::runtime_error("Tensor_x::add_backward => result grad is missing");
        }
        if (tr_a.requires_grad && tr_a.grad.size() != tr_a.data.size()) {
            tr_a.grad.assign(tr_a.data.size(), 0.0f);
        }
        if (tr_b.requires_grad && tr_b.grad.size() != tr_b.data.size()) {
            tr_b.grad.assign(tr_b.data.size(), 0.0f);
        }
        for (size_t index = 0; index < result.grad.size(); index++) {
            float upstream = result.grad[index];
            if (tr_a.requires_grad) {
                tr_a.grad[index] += upstream;
            }
            if (tr_b.requires_grad) {
                tr_b.grad[index] += upstream;
            }
        }
    }
}
