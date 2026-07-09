#include "../../include/handlers/ChessMoveHandler.h"

void ChessMoveHandler::handle(const http::HttpRequest& req, http::HttpResponse* resp)
{
    try
    {
        auto session = server_->getSessionManager()->getSession(req, resp);
        LOG_INFO << "session->getValue(\"isLoggedIn\") = " << session->getValue("isLoggedIn");

        if (session->getValue("isLoggedIn") != "true")
        {
            json errorResp;
            errorResp["success"] = false;
            errorResp["message"] = "Unauthorized";
            std::string errorBody = errorResp.dump(4);

            server_->packageResp(req.getVersion(), http::HttpResponse::k401Unauthorized,
                                 "Unauthorized", true, "application/json",
                                 errorBody.size(), errorBody, resp);
            return;
        }

        json parsed = json::parse(req.getBody());

        std::string userMove = parsed.contains("move") ? parsed["move"].get<std::string>() : "";
        std::string modelType = parsed.contains("modelType") ? parsed["modelType"].get<std::string>() : "1";

        std::vector<std::string> moves;
        if (parsed.contains("moves") && parsed["moves"].is_array())
        {
            for (auto& item : parsed["moves"])
            {
                moves.push_back(item.get<std::string>());
            }
        }

        if (userMove.empty())
        {
            json errorResp;
            errorResp["success"] = false;
            errorResp["message"] = "move is empty";
            std::string errorBody = errorResp.dump(4);

            resp->setStatusLine(req.getVersion(), http::HttpResponse::k400BadRequest, "Bad Request");
            resp->setCloseConnection(true);
            resp->setContentType("application/json");
            resp->setContentLength(errorBody.size());
            resp->setBody(errorBody);
            return;
        }

        int userId = std::stoi(session->getValue("userId"));
        std::string username = session->getValue("username");
        std::string chessSessionId = "chess_" + std::to_string(userId);

        std::string history;
        for (size_t i = 0; i < moves.size(); ++i)
        {
            history += std::to_string(i + 1) + ". " + moves[i] + "\n";
        }

        std::string prompt =
            "你是一名严谨的国际象棋陪练教练。"
            "用户和AI都使用 UCI 坐标格式走棋，例如 e2e4、g1f3、b8c6。"
            "请根据当前走法历史，为黑方或下一方推荐一步合法且常见的走法。"
            "不要编造复杂战术，不要输出不确定或过长解释。"
            "输出必须严格使用下面两行格式：\\n"
            "推荐走法：一个UCI走法\\n"
            "理由：一句简短中文理由，说明中心控制、出子、王安全或兵形结构即可。\\n"
            "示例：\\n"
            "推荐走法：e7e5\\n"
            "理由：黑方争夺中心，并为后续马和象的出动创造空间。\\n\\n"
            "当前走法历史：\\n" + history +
            "\\n用户最新走法：" + userMove + "\\n";

        AIHelper helper;
        std::string aiAnswer = helper.chat(userId, username, chessSessionId, prompt, modelType);

        json successResp;
        successResp["success"] = true;
        successResp["information"] = aiAnswer;

        std::string successBody = successResp.dump(4);

        resp->setStatusLine(req.getVersion(), http::HttpResponse::k200Ok, "OK");
        resp->setCloseConnection(false);
        resp->setContentType("application/json");
        resp->setContentLength(successBody.size());
        resp->setBody(successBody);
    }
    catch (const std::exception& e)
    {
        json failureResp;
        failureResp["success"] = false;
        failureResp["message"] = e.what();
        std::string failureBody = failureResp.dump(4);

        resp->setStatusLine(req.getVersion(), http::HttpResponse::k400BadRequest, "Bad Request");
        resp->setCloseConnection(true);
        resp->setContentType("application/json");
        resp->setContentLength(failureBody.size());
        resp->setBody(failureBody);
    }
}
