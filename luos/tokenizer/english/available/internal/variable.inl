std::vector<std::string> token;
std::map<std::string, int> id_of;
std::map<std::pair<std::string, std::string>, int> rank;
std::vector<std::string> added;
std::array<std::string, 256> byte_symbol;
std::map<char32_t, unsigned char> symbol_byte;
std::vector<std::pair<char32_t, char32_t>> letter_span;
std::vector<std::pair<char32_t, char32_t>> number_span;
