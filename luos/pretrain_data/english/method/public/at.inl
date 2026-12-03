namespace Gnik_luos {
    inline void Pretrain_data::at(size_t index, std::vector<int>& token, std::vector<int>& label) {
        if (index >= count) {
            throw std::runtime_error("Pretrain_data::at => index is out of range");
        }
        token = token_row[index];
        label = label_row[index];
    }
}
