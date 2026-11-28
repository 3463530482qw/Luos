namespace Gnik_luos {
    inline void Server::load(const simdjson::dom::element& json) {
        if (server_running.load()) {
            throw std::runtime_error("Server::load => The server is running");
        }
        simdjson::dom::object object;
        if (json.get_object().get(object)) {
            throw std::runtime_error("Server::load => JSON is not an object");
        }
        std::string_view string_value;
        int64_t integer_value;
        uint64_t unsigned_value;
        for (auto field : object) {
            if (field.key == "bind_address") {
                if (field.value.get_string().get(string_value)) {
                    throw std::runtime_error("Server::load => bind_address is not a string");
                }
                config.bind_address = string_value;
            } else if (field.key == "port") {
                if (field.value.get_int64().get(integer_value)) {
                    throw std::runtime_error("Server::load => port is not an integer");
                }
                if (integer_value < 0 || integer_value > 65535) {
                    throw std::runtime_error("Server::load => port is out of range");
                }
                config.port = static_cast<int>(integer_value);
            } else if (field.key == "certificate_path") {
                if (field.value.get_string().get(string_value)) {
                    throw std::runtime_error("Server::load => certificate_path is not a string");
                }
                config.certificate_path = string_value;
            } else if (field.key == "private_key_path") {
                if (field.value.get_string().get(string_value)) {
                    throw std::runtime_error("Server::load => private_key_path is not a string");
                }
                config.private_key_path = string_value;
            } else if (field.key == "private_key_password") {
                if (field.value.get_string().get(string_value)) {
                    throw std::runtime_error("Server::load => private_key_password is not a string");
                }
                config.private_key_password = string_value;
            } else if (field.key == "thread_quantity") {
                if (field.value.get_uint64().get(unsigned_value)) {
                    throw std::runtime_error("Server::load => thread_quantity is not an unsigned integer");
                }
                if (unsigned_value == 0) {
                    throw std::runtime_error("Server::load => thread_quantity is zero");
                }
                config.thread_quantity = static_cast<size_t>(unsigned_value);
            } else if (field.key == "payload_max_length") {
                if (field.value.get_uint64().get(unsigned_value)) {
                    throw std::runtime_error("Server::load => payload_max_length is not an unsigned integer");
                }
                if (unsigned_value == 0) {
                    throw std::runtime_error("Server::load => payload_max_length is zero");
                }
                config.payload_max_length = static_cast<size_t>(unsigned_value);
            } else if (field.key == "read_timeout") {
                if (field.value.get_int64().get(integer_value)) {
                    throw std::runtime_error("Server::load => read_timeout is not an integer");
                }
                if (integer_value < 0) {
                    throw std::runtime_error("Server::load => read_timeout is negative");
                }
                config.read_timeout = static_cast<time_t>(integer_value);
            } else if (field.key == "write_timeout") {
                if (field.value.get_int64().get(integer_value)) {
                    throw std::runtime_error("Server::load => write_timeout is not an integer");
                }
                if (integer_value < 0) {
                    throw std::runtime_error("Server::load => write_timeout is negative");
                }
                config.write_timeout = static_cast<time_t>(integer_value);
            }
        }
    }
}
