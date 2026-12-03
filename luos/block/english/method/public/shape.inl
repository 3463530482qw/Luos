namespace Gnik_luos {
    inline void Block::shape(size_t hidden_count, size_t intermediate_count, size_t query_head, size_t key_head, size_t expert_count, size_t top_count) {
        if (hidden_count == 0 || hidden_count % 2 != 0 || intermediate_count == 0) {
            throw std::runtime_error("Block::shape => hidden count is not even");
        }
        if (query_head == 0 || key_head == 0 || hidden_count % query_head != 0 || query_head % key_head != 0 || (hidden_count / query_head) % 2 != 0) {
            throw std::runtime_error("Block::shape => head count doesn't match");
        }
        size_t head_dim = hidden_count / query_head;
        head_count = query_head;
        kv_count = key_head;
        input_norm.shape(hidden_count);
        q_proj.shape(hidden_count, hidden_count);
        k_proj.shape(hidden_count, key_head * head_dim);
        v_proj.shape(hidden_count, key_head * head_dim);
        q_norm.shape(head_dim);
        k_norm.shape(head_dim);
        q_norm.head_count = query_head;
        k_norm.head_count = key_head;
        o_proj.shape(hidden_count, hidden_count);
        post_norm.shape(hidden_count);
        mlp.shape(hidden_count, intermediate_count);
        moe = expert_count > 0;
        if (moe) {
            mixture.shape(hidden_count, intermediate_count, expert_count, top_count);
        }
    }
}
