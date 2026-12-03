namespace Gnik_luos {
    inline void Feed_forward::shape(size_t hidden_count, size_t intermediate_count) {
        gate.shape(hidden_count, intermediate_count);
        up.shape(hidden_count, intermediate_count);
        down.shape(intermediate_count, hidden_count);
    }
}
