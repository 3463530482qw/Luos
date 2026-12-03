namespace Gnik_luos {
    inline void Checkpoint::load(const std::string& path, Adamw& optimizer, int& epoch, int& step) {
        std::ifstream input(path, std::ios::binary);
        if (!input) {
            throw std::runtime_error("Checkpoint::load => file is missing");
        }
        char magic[8] = {};
        input.read(magic, 8);
        if (!input || magic[0] != 'L' || magic[1] != 'U' || magic[2] != 'O' || magic[3] != 'S' || magic[4] != 'C' || magic[5] != 'K' || magic[6] != 'P' || magic[7] != '1') {
            throw std::runtime_error("Checkpoint::load => file is broken");
        }
        int count = 0;
        input.read(reinterpret_cast<char*>(&epoch), sizeof(int));
        input.read(reinterpret_cast<char*>(&step), sizeof(int));
        input.read(reinterpret_cast<char*>(&optimizer.step_count), sizeof(int));
        input.read(reinterpret_cast<char*>(&optimizer.beta1_power), sizeof(float));
        input.read(reinterpret_cast<char*>(&optimizer.beta2_power), sizeof(float));
        input.read(reinterpret_cast<char*>(&optimizer.learning_rate), sizeof(float));
        input.read(reinterpret_cast<char*>(&optimizer.beta1), sizeof(float));
        input.read(reinterpret_cast<char*>(&optimizer.beta2), sizeof(float));
        input.read(reinterpret_cast<char*>(&optimizer.eps), sizeof(float));
        input.read(reinterpret_cast<char*>(&optimizer.weight_decay), sizeof(float));
        input.read(reinterpret_cast<char*>(&count), sizeof(int));
        if (!input || count < 0 || static_cast<size_t>(count) != optimizer.parameter.size()) {
            throw std::runtime_error("Checkpoint::load => parameter count doesn't match");
        }
        for (int index = 0; index < count; index++) {
            Tensor& value = *optimizer.parameter[static_cast<size_t>(index)];
            int size = 0;
            input.read(reinterpret_cast<char*>(&size), sizeof(int));
            if (!input || size < 0 || static_cast<size_t>(size) != value.data.size()) {
                throw std::runtime_error("Checkpoint::load => parameter size doesn't match");
            }
            value.data.resize(static_cast<size_t>(size));
            optimizer.moment[static_cast<size_t>(index)].resize(static_cast<size_t>(size));
            optimizer.velocity[static_cast<size_t>(index)].resize(static_cast<size_t>(size));
            input.read(reinterpret_cast<char*>(value.data.data()), sizeof(float) * static_cast<size_t>(size));
            input.read(reinterpret_cast<char*>(optimizer.moment[static_cast<size_t>(index)].data()), sizeof(float) * static_cast<size_t>(size));
            input.read(reinterpret_cast<char*>(optimizer.velocity[static_cast<size_t>(index)].data()), sizeof(float) * static_cast<size_t>(size));
            if (!input) {
                throw std::runtime_error("Checkpoint::load => file is truncated");
            }
        }
    }
}
