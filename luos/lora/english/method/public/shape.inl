namespace Gnik_luos {
    inline void Lora::shape(size_t in_count, size_t out_count, size_t rank, float alpha) {
        if (in_count == 0 || out_count == 0 || rank == 0) {
            throw std::runtime_error("Lora::shape => rank is empty");
        }
        scale = alpha < 0.0f ? 1.0f : alpha / static_cast<float>(rank);
        down.reshape(rank, in_count);
        up.reshape(out_count, rank);
        down.requires_grad = true;
        up.requires_grad = true;
        for (float& value : down.data) {
            value = 0.02f;
        }
    }
}
