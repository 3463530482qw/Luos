namespace Gnik_luos {
    inline void Block::adapt(size_t rank, float alpha) {
        auto attach = [&](Linear& layer) {
            if (layer.weight.shape.size() == 2 && layer.weight.shape[0] != 0 && layer.weight.shape[0] == layer.weight.shape[1]) {
                layer.adapt(rank, alpha);
            }
        };
        attach(q_proj);
        attach(k_proj);
        attach(v_proj);
        attach(o_proj);
        attach(mlp.gate);
        attach(mlp.up);
        attach(mlp.down);
        if (moe) {
            attach(mixture.gate);
            for (Feed_forward& item : mixture.expert) {
                attach(item.gate);
                attach(item.up);
                attach(item.down);
            }
        }
    }
}
