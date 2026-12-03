namespace Gnik_luos {
    inline void Block::shape(size_t hidden_count, size_t intermediate_count) {
        if (hidden_count == 0 || hidden_count % 2 != 0 || intermediate_count == 0) {
            throw std::runtime_error("Block::shape => hidden count is not even");
        }
        input_norm.shape(hidden_count);
        q_proj.shape(hidden_count, hidden_count);
        k_proj.shape(hidden_count, hidden_count);
        v_proj.shape(hidden_count, hidden_count);
        q_norm.shape(hidden_count);
        k_norm.shape(hidden_count);
        o_proj.shape(hidden_count, hidden_count);
        post_norm.shape(hidden_count);
        mlp.shape(hidden_count, intermediate_count);
    }
}
