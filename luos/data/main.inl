namespace Gnik_luos {
    inline Database::Database() {}
    inline Database::~Database() {
        close();
    }
}
