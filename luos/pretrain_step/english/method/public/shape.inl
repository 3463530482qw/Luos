namespace Gnik_luos {
    inline void Pretrain_step::shape(size_t vocab, size_t hidden, size_t layer_count, size_t query_head, size_t key_head, size_t expert_count, size_t top_count) {
        if (vocab == 0 || hidden == 0 || hidden % 2 != 0) {
            throw std::runtime_error("Pretrain_step::shape => hidden count is not even");
        }
        if (layer_count == 0) {
            throw std::runtime_error("Pretrain_step::shape => layer count is empty");
        }
        if (!layer.empty() && layer.size() != layer_count && !optimizer.parameter.empty()) {
            throw std::runtime_error("Pretrain_step::shape => layer count already set");
        }
        embedding.shape(vocab, hidden);
        tie(embedding, head);
        layer.resize(layer_count);
        for (Block& item : layer) {
            item.shape(hidden, hidden, query_head, key_head, expert_count, top_count);
        }
        final_norm.shape(hidden);
        optimizer.add(embedding.weight);
        for (Block& item : layer) {
            optimizer.add(item.input_norm.weight);
            optimizer.add(item.q_proj.weight);
            optimizer.add(item.k_proj.weight);
            optimizer.add(item.v_proj.weight);
            optimizer.add(item.q_norm.weight);
            optimizer.add(item.k_norm.weight);
            optimizer.add(item.o_proj.weight);
            optimizer.add(item.post_norm.weight);
            if (item.moe) {
                optimizer.add(item.mixture.gate.weight);
                for (Feed_forward& expert : item.mixture.expert) {
                    optimizer.add(expert.gate.weight);
                    optimizer.add(expert.up.weight);
                    optimizer.add(expert.down.weight);
                }
            } else {
                optimizer.add(item.mlp.gate.weight);
                optimizer.add(item.mlp.up.weight);
                optimizer.add(item.mlp.down.weight);
            }
        }
        optimizer.add(final_norm.weight);
    }
}
