namespace Gnik_luos {
    inline uint64_t next_texture_identity() {
        static std::atomic<uint64_t> counter{0};
        return ++counter;
    }
}
