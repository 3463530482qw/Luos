void shape(size_t hidden_count, size_t intermediate_count, size_t query_head = 1, size_t key_head = 1, size_t expert_count = 0, size_t top_count = 1);
void adapt(size_t rank, float alpha = -1.0f);
void forward(const Tensor& input);
void backward(Tensor& input);
