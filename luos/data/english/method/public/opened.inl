namespace Gnik_luos {
    inline bool Database::opened() const {
        std::scoped_lock lock(guard);
        return connection != nullptr;
    }
}
