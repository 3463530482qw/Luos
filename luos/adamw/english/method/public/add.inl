namespace Gnik_luos {
    inline void Adamw::add(Tensor& value) {
        if (value.data.empty()) {
            throw std::runtime_error("Adamw::add => parameter is empty");
        }
        for (Tensor* existing : parameter) {
            if (existing == &value) {
                return;
            }
        }
        parameter.push_back(&value);
        moment.push_back(std::vector<float>(value.data.size(), 0.0f));
        velocity.push_back(std::vector<float>(value.data.size(), 0.0f));
    }
}
