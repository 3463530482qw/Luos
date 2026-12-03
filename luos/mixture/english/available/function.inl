void shape(size_t hidden_count, size_t intermediate_count, size_t count, size_t top);
void forward(const Tensor& input);
void backward(Tensor& input);
