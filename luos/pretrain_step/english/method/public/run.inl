namespace Gnik_luos {
    inline void Pretrain_step::run(const std::vector<int>& token, const std::vector<int>& label, float max_norm) {
        if (token.size() < 2 || label.size() != token.size()) {
            throw std::runtime_error("Pretrain_step::run => token and label length doesn't match");
        }
        if (layer.empty()) {
            throw std::runtime_error("Pretrain_step::run => layer is empty");
        }
        optimizer.learning_rate = learning_rate(optimizer.step_count + 1, total_steps, base_learning_rate, warmup_ratio);
        embedding.forward(token);
        layer[0].forward(embedding.result);
        for (size_t index = 1; index < layer.size(); index++) {
            layer[index].forward(layer[index - 1].result);
        }
        final_norm.forward(layer.back().result);
        head.forward(final_norm.result);
        size_t row_count = token.size() - 1;
        size_t vocab = embedding.weight.shape[0];
        shifted.shape = {row_count, vocab};
        shifted.data.assign(row_count * vocab, 0.0f);
        shifted.grad.clear();
        for (size_t row = 0; row < row_count; row++) {
            for (size_t column = 0; column < vocab; column++) {
                shifted.data[row * vocab + column] = head.result.data[row * vocab + column];
            }
        }
        std::vector<int> next_label(label.begin() + 1, label.end());
        entropy.forward(shifted, next_label);
        loss = entropy.loss;
        for (Block& item : layer) {
            if (item.moe) {
                loss += item.mixture.aux_loss;
            }
        }
        shifted.requires_grad = true;
        entropy.backward(shifted);
        head.result.grad.assign(head.result.data.size(), 0.0f);
        for (size_t row = 0; row < row_count; row++) {
            for (size_t column = 0; column < vocab; column++) {
                head.result.grad[row * vocab + column] = shifted.grad[row * vocab + column];
            }
        }
        final_norm.result.requires_grad = true;
        head.backward(final_norm.result);
        layer.back().result.requires_grad = true;
        final_norm.backward(layer.back().result);
        for (size_t index = layer.size(); index > 0; index--) {
            Tensor& incoming = index == 1 ? embedding.result : layer[index - 2].result;
            incoming.requires_grad = true;
            layer[index - 1].backward(incoming);
        }
        embedding.backward();
        optimizer.clip_grad(max_norm);
        optimizer.step();
        for (Tensor* item : optimizer.parameter) {
            Tensor& value = *item;
            value.zero_grad();
        }
    }
}
