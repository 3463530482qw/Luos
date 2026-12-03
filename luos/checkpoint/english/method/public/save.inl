namespace Gnik_luos {
    inline void Checkpoint::save(const std::string& path, Adamw& optimizer, int epoch, int step) {
        std::string temp = path + ".tmp";
        std::ofstream output(temp, std::ios::binary);
        if (!output) {
            throw std::runtime_error("Checkpoint::save => file is missing");
        }
        char magic[8] = {'L', 'U', 'O', 'S', 'C', 'K', 'P', '1'};
        output.write(magic, 8);
        int count = static_cast<int>(optimizer.parameter.size());
        output.write(reinterpret_cast<const char*>(&epoch), sizeof(int));
        output.write(reinterpret_cast<const char*>(&step), sizeof(int));
        output.write(reinterpret_cast<const char*>(&optimizer.step_count), sizeof(int));
        output.write(reinterpret_cast<const char*>(&optimizer.beta1_power), sizeof(float));
        output.write(reinterpret_cast<const char*>(&optimizer.beta2_power), sizeof(float));
        output.write(reinterpret_cast<const char*>(&optimizer.learning_rate), sizeof(float));
        output.write(reinterpret_cast<const char*>(&optimizer.beta1), sizeof(float));
        output.write(reinterpret_cast<const char*>(&optimizer.beta2), sizeof(float));
        output.write(reinterpret_cast<const char*>(&optimizer.eps), sizeof(float));
        output.write(reinterpret_cast<const char*>(&optimizer.weight_decay), sizeof(float));
        output.write(reinterpret_cast<const char*>(&count), sizeof(int));
        for (int index = 0; index < count; index++) {
            Tensor& value = *optimizer.parameter[static_cast<size_t>(index)];
            int size = static_cast<int>(value.data.size());
            if (optimizer.moment[static_cast<size_t>(index)].size() != value.data.size() || optimizer.velocity[static_cast<size_t>(index)].size() != value.data.size()) {
                throw std::runtime_error("Checkpoint::save => moment is missing");
            }
            output.write(reinterpret_cast<const char*>(&size), sizeof(int));
            output.write(reinterpret_cast<const char*>(value.data.data()), sizeof(float) * static_cast<size_t>(size));
            output.write(reinterpret_cast<const char*>(optimizer.moment[static_cast<size_t>(index)].data()), sizeof(float) * static_cast<size_t>(size));
            output.write(reinterpret_cast<const char*>(optimizer.velocity[static_cast<size_t>(index)].data()), sizeof(float) * static_cast<size_t>(size));
        }
        output.close();
        if (!output) {
            throw std::runtime_error("Checkpoint::save => file is truncated");
        }
        std::filesystem::remove(path);
        std::filesystem::rename(temp, path);
    }
}
