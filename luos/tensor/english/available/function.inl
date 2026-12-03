void add(const Tensor& tr_a, const Tensor& tr_b);
void add_backward(Tensor& tr_a, Tensor& tr_b);
void matmul(const Tensor& tr_a, const Tensor& tr_b);
void matmul_backward(Tensor& tr_a, Tensor& tr_b);
