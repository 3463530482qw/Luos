namespace Gnik_luos {
    inline void Pretrain_step::shape(size_t vocab, size_t hidden) {
        if (vocab == 0 || hidden == 0) {
            throw std::runtime_error("Pretrain_step::shape => vocab or hidden is empty");
        }
        embedding.shape(vocab, hidden);
        tie(embedding, head);
        optimizer.add(embedding.weight);
    }
}
