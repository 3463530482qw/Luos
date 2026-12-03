namespace Gnik_luos {
    inline void Tensor_x::add(const Tensor& tr_a, const Tensor& tr_b) {
        if (tr_a.shape != tr_b.shape || tr_a.data.size() != tr_b.data.size()) {
            throw std::runtime_error("Tensor_x::add => shape doesn't match");
        }
        result.shape = tr_a.shape;
        result.data.resize(tr_a.data.size());
        result.grad.clear();
        result.requires_grad = false;
        for (size_t index = 0; index < tr_a.data.size(); index++) {
            result.data[index] = tr_a.data[index] + tr_b.data[index];
        }
    }
}
