namespace Gnik_luos {
    inline void Block::backward(Tensor& input) {
        if (result.grad.size() != result.data.size() || attn_sum.shape != input.shape || result.shape != input.shape) {
            throw std::runtime_error("Block::backward => result grad is missing");
        }
        post_norm.result.requires_grad = true;
        if (moe) {
            mixture.result.grad = result.grad;
            mixture.backward(post_norm.result);
        } else {
            mlp.result.grad = result.grad;
            mlp.backward(post_norm.result);
        }
        attn_sum.requires_grad = true;
        post_norm.backward(attn_sum);
        for (size_t index = 0; index < result.grad.size(); index++) {
            attn_sum.grad[index] += result.grad[index];
        }
        if (input.requires_grad && input.grad.size() != input.data.size()) {
            input.grad.assign(input.data.size(), 0.0f);
        }
        if (input.requires_grad) {
            for (size_t index = 0; index < attn_sum.grad.size(); index++) {
                input.grad[index] += attn_sum.grad[index];
            }
        }
        o_proj.result.grad = attn_sum.grad;
        attention.result.requires_grad = true;
        o_proj.backward(attention.result);
        rope.q_result.requires_grad = true;
        rope.k_result.requires_grad = true;
        v_proj.result.requires_grad = true;
        attention.backward(rope.q_result, rope.k_result, v_proj.result);
        q_norm.result.requires_grad = true;
        k_norm.result.requires_grad = true;
        rope.backward(q_norm.result, k_norm.result);
        q_proj.result.requires_grad = true;
        k_proj.result.requires_grad = true;
        input_norm.result.requires_grad = true;
        q_norm.backward(q_proj.result);
        k_norm.backward(k_proj.result);
        q_proj.backward(input_norm.result);
        k_proj.backward(input_norm.result);
        v_proj.backward(input_norm.result);
        input_norm.backward(input);
    }
}
