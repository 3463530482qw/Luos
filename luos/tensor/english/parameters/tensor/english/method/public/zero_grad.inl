namespace Gnik_luos {
    inline void Tensor::zero_grad() {
        grad.assign(data.size(), 0.0f);
    }
}
