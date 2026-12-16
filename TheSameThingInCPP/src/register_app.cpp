#include "register_app.hpp"

#include <exception>
#include <stdexcept>

#include "json.hpp"
#include "url_creation.hpp"

namespace svc {

Response register_handler(const std::optional<std::string>& body) {
    Response response;
    response.headers = default_headers();
    try {
        if (!body) throw std::invalid_argument("body is null");
        JsonValue data = parse_json(*body);
        UrlCreation req;
        auto it = data.obj.find("url");
        if (it != data.obj.end()) {
            if (it->second.kind != JsonValue::Kind::String) {
                throw std::invalid_argument("url must be a string");
            }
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

}  // namespace svc
