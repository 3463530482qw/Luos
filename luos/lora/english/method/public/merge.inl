namespace Gnik_luos {
    inline void Lora::merge(Tensor& weight) {
        if (weight.shape.size() != 2 || down.shape.size() != 2 || up.shape.size() != 2) {
            throw std::runtime_error("Lora::merge => shape doesn't match");
        }
        size_t out_count = up.shape[0];
        size_t rank = down.shape[0];
        size_t in_count = down.shape[1];
        if (weight.shape[0] != out_count || weight.shape[1] != in_count || up.shape[1] != rank) {
            throw std::runtime_error("Lora::merge => shape doesn't match");
        }
        for (size_t out = 0; out < out_count; out++) {
            for (size_t in = 0; in < in_count; in++) {
                float sum = 0.0f;
                for (size_t index = 0; index < rank; index++) {
                    sum += up.data[out * rank + index] * down.data[index * in_count + in];
                }
                weight.data[out * in_count + in] += sum * scale;
            }
        }
    }
}
