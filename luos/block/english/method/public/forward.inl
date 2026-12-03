namespace Gnik_luos {
    inline void Block::forward(const Tensor& input) {
        if (input.shape.size() != 2 || input_norm.weight.shape.size() != 1 || input.shape[1] != input_norm.weight.shape[0]) {
            throw std::runtime_error("Block::forward => shape doesn't match");
        }
        size_t sequence = input.shape[0];
        size_t hidden_count = input.shape[1];
        input_norm.forward(input);
        q_proj.forward(input_norm.result);
        k_proj.forward(input_norm.result);
        v_proj.forward(input_norm.result);
        q_norm.forward(q_proj.result);
        k_norm.forward(k_proj.result);
        attention.head_count = head_count;
        attention.kv_count = kv_count;
        rope.prepare(sequence, q_norm.weight.shape[0]);
        rope.forward(q_norm.result, k_norm.result);
        attention.forward(rope.q_result, rope.k_result, v_proj.result);
        o_proj.forward(attention.result);
        attn_sum.shape = input.shape;
        attn_sum.data.resize(input.data.size());
        attn_sum.grad.clear();
        attn_sum.requires_grad = false;
        for (size_t index = 0; index < input.data.size(); index++) {
            attn_sum.data[index] = input.data[index] + o_proj.result.data[index];
        }
        post_norm.forward(attn_sum);
        if (moe) {
            mixture.forward(post_norm.result);
        } else {
            mlp.forward(post_norm.result);
        }
        const std::vector<float>& mixed = moe ? mixture.result.data : mlp.result.data;
        result.shape = input.shape;
        result.data.resize(input.data.size());
        result.grad.clear();
        result.requires_grad = false;
        for (size_t index = 0; index < attn_sum.data.size(); index++) {
            result.data[index] = attn_sum.data[index] + mixed[index];
        }
    }
}
