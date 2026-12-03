namespace Gnik_luos {
    inline void tie(Embedding& embedding, Linear& head) {
        if (embedding.weight.shape.size() != 2 || embedding.weight.shape[0] == 0 || embedding.weight.shape[1] == 0) {
            throw std::runtime_error("tie => embedding weight is missing");
        }
        head.tied_weight = &embedding.weight;
    }
}
