void load(const simdjson::dom::element& json);
Server& get(std::string_view path, Server_handler handler);
Server& post(std::string_view path, Server_handler handler);
void start();
void stop();
void wait();
bool running() const;
