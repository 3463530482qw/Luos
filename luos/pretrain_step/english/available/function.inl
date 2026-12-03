void shape(size_t vocab, size_t hidden, size_t layer_count, size_t query_head = 1, size_t key_head = 1, size_t expert_count = 0, size_t top_count = 1);
void adapt(size_t rank, float alpha = -1.0f);
void run(const std::vector<int>& token, const std::vector<int>& label, float max_norm);
