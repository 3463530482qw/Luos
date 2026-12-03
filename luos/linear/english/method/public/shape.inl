namespace Gnik_luos {
    inline void Linear::shape(size_t in_count, size_t out_count) {
        weight.reshape(out_count, in_count);
        weight.requires_grad = true;
    }
}
