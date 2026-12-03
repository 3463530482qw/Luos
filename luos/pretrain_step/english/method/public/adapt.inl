namespace Gnik_luos {
    inline void Pretrain_step::adapt(size_t rank, float alpha) {
        if (layer.empty()) {
            throw std::runtime_error("Pretrain_step::adapt => layer is empty");
        }
        for (Block& item : layer) {
            item.adapt(rank, alpha);
        }
        for (Tensor* item : optimizer.parameter) {
            Tensor& value = *item;
            value.requires_grad = false;
        }
        auto add_adapter = [&](Linear& layer) {
            if (layer.adapted) {
                optimizer.add(layer.adapter.down);
                optimizer.add(layer.adapter.up);
            }
        };
        for (Block& item : layer) {
            add_adapter(item.q_proj);
            add_adapter(item.k_proj);
            add_adapter(item.v_proj);
            add_adapter(item.o_proj);
            add_adapter(item.mlp.gate);
            add_adapter(item.mlp.up);
            add_adapter(item.mlp.down);
            if (item.moe) {
                add_adapter(item.mixture.gate);
                for (Feed_forward& expert : item.mixture.expert) {
                    add_adapter(expert.gate);
                    add_adapter(expert.up);
                    add_adapter(expert.down);
                }
            }
        }
    }
}
