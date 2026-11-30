namespace Gnik_luos {
    inline void Database::private_apply_pragmas() {
        execute(config.write_ahead_log ? "PRAGMA journal_mode=WAL" : "PRAGMA journal_mode=DELETE");
        execute(config.full_synchronous ? "PRAGMA synchronous=FULL" : "PRAGMA synchronous=NORMAL");
        execute("PRAGMA foreign_keys=ON");
        execute("PRAGMA journal_size_limit=67108864");
    }
}
