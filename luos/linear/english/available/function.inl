void shape(size_t in_count, size_t out_count);
void adapt(size_t rank, float alpha = -1.0f);
void merge();
void forward(const Tensor& input);
void backward(Tensor& input);
