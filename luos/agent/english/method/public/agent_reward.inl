namespace Gnik_luos {
    inline float agent_reward(const std::string& response, const std::vector<std::string>& ground, const std::vector<std::string>& valid_name, bool unfinished) {
        auto count_tag = [&](const std::string& tag) {
            size_t count = 0;
            size_t at = 0;
            while ((at = response.find(tag, at)) != std::string::npos) {
                count++;
                at += tag.size();
            }
            return count;
        };
        auto read_name = [&](const std::string& body) {
            size_t key = body.find("\"name\"");
            if (key == std::string::npos) {
                return std::string();
            }
            size_t colon = body.find(':', key + 6);
            if (colon == std::string::npos) {
                return std::string();
            }
            size_t quote = body.find('"', colon + 1);
            if (quote == std::string::npos) {
                return std::string();
            }
            size_t end = body.find('"', quote + 1);
            if (end == std::string::npos) {
                return std::string();
            }
            return body.substr(quote + 1, end - quote - 1);
        };
        std::vector<std::string> call;
        size_t at = 0;
        while ((at = response.find("<tool_call>", at)) != std::string::npos) {
            size_t body = at + 11;
            size_t stop = response.find("</tool_call>", body);
            if (stop == std::string::npos) {
                break;
            }
            std::string name = read_name(response.substr(body, stop - body));
            if (!name.empty()) {
                call.push_back(name);
            }
            at = stop + 13;
        }
        float reward = -0.5f * static_cast<float>(count_tag("<tool_call>") > count_tag("</tool_call>") ? count_tag("<tool_call>") - count_tag("</tool_call>") : count_tag("</tool_call>") - count_tag("<tool_call>"));
        auto clipped = [](float value) {
            if (value > 3.0f) {
                return 3.0f;
            }
            if (value < -3.0f) {
                return -3.0f;
            }
            return value;
        };
        if (call.empty()) {
            size_t length = 0;
            size_t index = 0;
            while (index < response.size() && (response[index] == ' ' || response[index] == '\n' || response[index] == '\r' || response[index] == '\t')) {
                index++;
            }
            size_t tail = response.size();
            while (tail > index && (response[tail - 1] == ' ' || response[tail - 1] == '\n' || response[tail - 1] == '\r' || response[tail - 1] == '\t')) {
                tail--;
            }
            length = tail - index;
            reward += length >= 5 && length <= 800 ? 0.5f : -0.5f;
            return clipped(reward);
        }
        size_t valid = 0;
        for (const std::string& name : call) {
            bool known = false;
            for (const std::string& item : valid_name) {
                if (item == name) {
                    known = true;
                }
            }
            if (known) {
                valid++;
            }
        }
        size_t extra = call.size() - valid;
        size_t gap = valid > ground.size() ? valid - ground.size() : ground.size() - valid;
        gap += extra;
        reward += gap == 0 ? 0.5f : -0.5f * static_cast<float>(gap);
        std::string final_text = response;
        size_t last = response.rfind("</tool_call>");
        if (!unfinished && last != std::string::npos) {
            final_text = response.substr(last + 13);
        }
        if (unfinished) {
            final_text.clear();
            reward -= 0.5f;
        }
        size_t verified = 0;
        for (const std::string& item : ground) {
            if (!item.empty() && final_text.find(item) != std::string::npos) {
                verified++;
            }
        }
        if (!ground.empty()) {
            reward += 2.5f * static_cast<float>(verified) / static_cast<float>(ground.size());
        }
        return clipped(reward);
    }
}
