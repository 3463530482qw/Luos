void shape(size_t in_count, size_t out_count, size_t rank, float alpha);
void forward(const Tensor& input, Tensor& result);
void backward(Tensor& input, const Tensor& result);
void merge(Tensor& weight);
