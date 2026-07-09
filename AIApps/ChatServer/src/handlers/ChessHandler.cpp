#include "../../include/handlers/ChessHandler.h"
#include "../../../../HttpServer/include/utils/FileUtil.h"

void ChessHandler::handle(const http::HttpRequest& req, http::HttpResponse* resp)
{
    try
    {
        auto session = server_->getSessionManager()->getSession(req, resp);
        LOG_INFO << "session->getValue(\"isLoggedIn\") = " << session->getValue("isLoggedIn");

        if (session->getValue("isLoggedIn") != "true")
        {
            json errorResp;
            errorResp["status"] = "error";
            errorResp["message"] = "Unauthorized";
            std::string errorBody = errorResp.dump(4);

            server_->packageResp(req.getVersion(), http::HttpResponse::k401Unauthorized,
                                 "Unauthorized", true, "application/json",
                                 errorBody.size(), errorBody, resp);
            return;
        }

        std::string reqFile("../AIApps/ChatServer/resource/chess.html");
        FileUtil fileOperator(reqFile);
        if (!fileOperator.isValid())
        {
            LOG_WARN << reqFile << " not exist.";
            fileOperator.resetDefaultFile();
        }

        std::vector<char> buffer(fileOperator.size());
        fileOperator.readFile(buffer);
        std::string htmlContent(buffer.data(), buffer.size());

        int userId = std::stoi(session->getValue("userId"));

        size_t headEnd = htmlContent.find("</head>");
        if (headEnd != std::string::npos)
        {
            std::string script = "<script>window.userId = " + std::to_string(userId) +
                                 "; sessionStorage.setItem('userId', '" +
                                 std::to_string(userId) + "');</script>";
            htmlContent.insert(headEnd, script);
        }

        resp->setStatusLine(req.getVersion(), http::HttpResponse::k200Ok, "OK");
        resp->setCloseConnection(false);
        resp->setContentType("text/html");
        resp->setContentLength(htmlContent.size());
        resp->setBody(htmlContent);
    }
    catch (const std::exception& e)
    {
        json failureResp;
        failureResp["status"] = "error";
        failureResp["message"] = e.what();
        std::string failureBody = failureResp.dump(4);

        resp->setStatusLine(req.getVersion(), http::HttpResponse::k400BadRequest, "Bad Request");
        resp->setCloseConnection(true);
        resp->setContentType("application/json");
        resp->setContentLength(failureBody.size());
        resp->setBody(failureBody);
    }
}
