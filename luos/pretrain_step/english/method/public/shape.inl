namespace Gnik_luos {
    inline void Pretrain_step::shape(size_t vocab, size_t hidden) {
        if (vocab == 0 || hidden == 0 || hidden % 2 != 0) {
            throw std::runtime_error("Pretrain_step::shape => hidden count is not even");
        }
        embedding.shape(vocab, hidden);
        tie(embedding, head);
        block.shape(hidden, hidden);
        final_norm.shape(hidden);
        optimizer.add(embedding.weight);
        optimizer.add(block.input_norm.weight);
        optimizer.add(block.q_proj.weight);
        optimizer.add(block.k_proj.weight);
        optimizer.add(block.v_proj.weight);
        optimizer.add(block.q_norm.weight);
        optimizer.add(block.k_norm.weight);
        optimizer.add(block.o_proj.weight);
        optimizer.add(block.post_norm.weight);
        optimizer.add(block.mlp.gate.weight);
        optimizer.add(block.mlp.up.weight);
        optimizer.add(block.mlp.down.weight);
        optimizer.add(final_norm.weight);
    }
}
