namespace Gnik_luos {
    inline void Embedding::shape(size_t vocab, size_t hidden) {
        if (vocab == 0 || hidden == 0) {
            throw std::runtime_error("Embedding::shape => vocab or hidden is empty");
        }
        weight.reshape(vocab, hidden);
        weight.requires_grad = true;
    }
}
