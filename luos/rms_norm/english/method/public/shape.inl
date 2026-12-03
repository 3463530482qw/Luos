namespace Gnik_luos {
    inline void Rms_norm::shape(size_t hidden_count) {
        weight.reshape(hidden_count);
        weight.requires_grad = true;
    }
}
