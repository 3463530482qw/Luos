namespace Gnik_luos {
    inline bool Tokenizer::gap(char32_t code) {
        if (code == 0x09 || code == 0x0A || code == 0x0B || code == 0x0C || code == 0x0D) {
            return true;
        }
        if (code == 0x20 || code == 0x85 || code == 0xA0 || code == 0x1680) {
            return true;
        }
        if (code >= 0x2000 && code <= 0x200A) {
            return true;
        }
        return code == 0x2028 || code == 0x2029 || code == 0x202F || code == 0x205F || code == 0x3000;
    }
}
