void 加载(const simdjson::dom::element& json) { load(json); }
Server& 获取(const std::string& path, Server_handler handler) { return get(path, handler); }
Server& 提交(const std::string& path, Server_handler handler) { return post(path, handler); }
void 启动() { start(); }
void 停止() { stop(); }
void 等待() { wait(); }
bool 运行中() const { return running(); }
