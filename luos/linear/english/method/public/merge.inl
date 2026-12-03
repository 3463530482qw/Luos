namespace Gnik_luos {
    inline void Linear::merge() {
        if (!adapted) {
            throw std::runtime_error("Linear::merge => adapter is missing");
        }
        Tensor& active = tied_weight == nullptr ? weight : *tied_weight;
        adapter.merge(active);
        adapted = false;
    }
}
