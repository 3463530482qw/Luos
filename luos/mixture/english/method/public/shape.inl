namespace Gnik_luos {
    inline void Mixture::shape(size_t hidden_count, size_t intermediate_count, size_t count, size_t top) {
        if (hidden_count == 0 || intermediate_count == 0 || count == 0 || top == 0 || top > count) {
            throw std::runtime_error("Mixture::shape => expert count doesn't match");
        }
        expert_count = count;
        top_count = top;
        gate.shape(hidden_count, count);
        expert.resize(count);
        for (Feed_forward& item : expert) {
            item.shape(hidden_count, intermediate_count);
        }
    }
}
