#include "register_handler.hpp"

#include <exception>
#include <stdexcept>

#include "json.hpp"
#include "url_creation.hpp"

Response register_handler(const std::optional<std::string>& body) {
    Response response;
    response.headers = default_headers();
    try {
        if (!body) throw std::runtime_error("body is missing");
        json::Value data = json::parse(*body);
        if (data.type != json::Value::Type::Object) throw std::runtime_error("body is not a JSON object");
        UrlCreation req;
        auto it = data.object.find("url");
        if (it != data.object.end()) {
            if (it->second.type != json::Value::Type::String)
                throw std::invalid_argument("Cannot be parsed to URL");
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
