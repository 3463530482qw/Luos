namespace Gnik_luos {
    inline void Linear::adapt(size_t rank, float alpha) {
        if (weight.shape.size() != 2 || weight.shape[0] == 0 || weight.shape[0] != weight.shape[1]) {
            throw std::runtime_error("Linear::adapt => weight is not square");
        }
        adapter.shape(weight.shape[1], weight.shape[0], rank, alpha);
        adapted = true;
    }
}
