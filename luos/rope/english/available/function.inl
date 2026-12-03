void prepare(size_t sequence, size_t head_dim);
void forward(const Tensor& q, const Tensor& k);
void backward(Tensor& q, Tensor& k);
