namespace Gnik_luos {
    inline std::vector<std::string> Tokenizer::split_text(const std::string& text) {
        std::vector<std::string> piece;
        size_t index = 0;
        const char* contraction[] = {"'s", "'t", "'re", "'ve", "'m", "'ll", "'d"};
        while (index < text.size()) {
            size_t begin = index;
            bool matched = false;
            for (const char* item : contraction) {
                size_t length = 0;
                while (item[length] != '\0') {
                    length++;
                }
                if (index + length <= text.size() && text.compare(index, length, item) == 0) {
                    index += length;
                    matched = true;
                    break;
                }
            }
            if (!matched) {
                auto take_run = [&](int kind) {
                    size_t saved = index;
                    if (index < text.size() && text[index] == ' ') {
                        index++;
                    }
                    size_t run = index;
                    while (index < text.size()) {
                        size_t mark = index;
                        char32_t code = read_code(text, index);
                        bool hit = false;
                        if (kind == 1) {
                            hit = letter(code);
                        } else if (kind == 2) {
                            hit = number(code);
                        } else {
                            hit = !letter(code) && !number(code) && !gap(code);
                        }
                        if (!hit) {
                            index = mark;
                            break;
                        }
                    }
                    if (index == run) {
                        index = saved;
                        return false;
                    }
                    return true;
                };
                auto gap_at = [&](size_t cursor) {
                    if (cursor >= text.size()) {
                        return false;
                    }
                    size_t mark = cursor;
                    char32_t code = read_code(text, mark);
                    return gap(code);
                };
                if (take_run(1) || take_run(2) || take_run(3)) {
                    matched = true;
                } else {
                    size_t saved = index;
                    size_t last = index;
                    size_t cursor = index;
                    bool any = false;
                    while (cursor < text.size()) {
                        size_t mark = cursor;
                        char32_t code = read_code(text, cursor);
                        if (!gap(code)) {
                            cursor = mark;
                            break;
                        }
                        any = true;
                        if (cursor == text.size() || gap_at(cursor)) {
                            last = cursor;
                        }
                    }
                    if (any && last != saved) {
                        index = last;
                        matched = true;
                    } else {
                        index = saved;
                        while (index < text.size()) {
                            size_t mark = index;
                            char32_t code = read_code(text, index);
                            if (!gap(code)) {
                                index = mark;
                                break;
                            }
                            matched = true;
                        }
                    }
                }
            }
            if (!matched || index == begin) {
                throw std::runtime_error("Tokenizer::encode => text is not split");
            }
            piece.push_back(text.substr(begin, index - begin));
        }
        return piece;
    }
}
