std::unique_ptr<httplib::SSLServer> server;
std::jthread listener;
std::atomic<bool> server_running{false};
std::vector<std::pair<std::string, Server_handler>> get_routes;
std::vector<std::pair<std::string, Server_handler>> post_routes;
