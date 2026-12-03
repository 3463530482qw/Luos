void shape(size_t hidden_count, size_t intermediate_count);
void forward(const Tensor& input);
void backward(Tensor& input);
