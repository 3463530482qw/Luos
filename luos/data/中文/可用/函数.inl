Database& 打开(const std::string& 路径) { return open(路径); }
void 关闭() { close(); }
bool 已打开() const { return opened(); }
int 执行(const std::string& 语句, const std::vector<std::string>& 参数 = {}) { return execute(语句, 参数); }
Database_rows 查询(const std::string& 语句, const std::vector<std::string>& 参数 = {}) { return query(语句, 参数); }
long long 插入(const std::string& 语句, const std::vector<std::string>& 参数 = {}) { return insert(语句, 参数); }
void 事务(const std::function<void()>& 主体) { transaction(主体); }
void 备份(const std::string& 路径) { backup(路径); }
void 导出json(const std::string& 表名, const std::string& 路径) { export_json(表名, 路径); }
void 导出sql(const std::string& 路径) { export_sql(路径); }
bool 健康() { return healthy(); }
int 模式版本() { return schema_version(); }
std::string 库版本() const { return library_version(); }
