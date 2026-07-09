#pragma once

#include "../../../../HttpServer/include/router/RouterHandler.h"
#include "../ChatServer.h"
#include "../AIUtil/AIHelper.h"

class ChessMoveHandler : public http::router::RouterHandler
{
public:
    explicit ChessMoveHandler(ChatServer* server) : server_(server) {}

    void handle(const http::HttpRequest& req, http::HttpResponse* resp) override;

private:
    ChatServer* server_;
};
