#include "english/parameters/database_config.inl"
#include "english/parameters/database_rows.inl"
namespace Gnik_luos {
    class Database {
        public:
            #include "english/available/variable.inl"
            #include "中文/可用/变量.inl"
        public:
            #include "english/available/function.inl"
            #include "中文/可用/函数.inl"
        private:
            #include "english/available/internal/variable.inl"
            #include "english/available/internal/function.inl"
        public:
            Database();
            ~Database();
    };
    using 数据库 = Database;
}
#include "english/method/public/open.inl"
#include "english/method/public/close.inl"
#include "english/method/public/opened.inl"
#include "english/method/public/execute.inl"
#include "english/method/public/query.inl"
#include "english/method/public/insert.inl"
#include "english/method/public/transaction.inl"
#include "english/method/public/backup.inl"
#include "english/method/public/export_json.inl"
#include "english/method/public/export_sql.inl"
#include "english/method/public/healthy.inl"
#include "english/method/public/schema_version.inl"
#include "english/method/public/library_version.inl"
#include "english/method/internal/private_ensure_opened.inl"
#include "english/method/internal/private_apply_pragmas.inl"
#include "english/method/internal/private_bind.inl"
#include "english/method/internal/private_quote_identifier.inl"
#include "english/method/internal/private_quote_text.inl"
#include "english/method/internal/private_quote_value.inl"
#include "english/method/internal/private_escape_json.inl"
#include "english/method/internal/private_wide_path.inl"
#include "english/method/internal/private_write_file.inl"
#include "english/method/internal/private_move_file.inl"
#include "main.inl"
