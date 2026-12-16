#include "register_svc/app.hpp"

#include <exception>
#include <stdexcept>

#include "register_svc/json.hpp"
#include "register_svc/models/url_creation.hpp"

namespace register_svc {

Response handler(const std::optional<std::string>& body) {
    Response response;
    response.headers = {{"Content-Type", "application/json"},
                        {"X-Custom-Header", "application/json"}};
    try {
        if (!body) throw std::invalid_argument("body is missing");
        const json::Value data = json::parse(*body);
        UrlCreation req;
        const auto it = data.obj.find("url");
        if (it != data.obj.end()) {
            if (it->second.type != json::Value::Type::String) throw std::invalid_argument("Cannot be parsed to URL");
            req.set_url(it->second.str);
        }
        response.body = "{url: {" + req.url() + "}}";
        response.status_code = 201;
    } catch (const std::exception& e) {
        response.body = std::string("Error whilst parsing body! err=[") + e.what() + "]";
        response.status_code = 500;
    }
    return response;
}

}  // namespace register_svc
