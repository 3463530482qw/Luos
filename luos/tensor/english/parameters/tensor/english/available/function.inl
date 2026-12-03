inline size_t size();
void reshape(size_t count);
void reshape(size_t row_count, size_t column_count);
float& at(size_t row, size_t column);
void zero_grad();
