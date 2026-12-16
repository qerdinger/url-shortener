#include "register_svc.hpp"

#include <exception>
#include <stdexcept>

#include "json.hpp"
#include "url_creation.hpp"

namespace register_svc {

svc::Response handler(const std::optional<std::string>& body) {
    svc::Response response;
    response.headers = svc::defaultHeaders();
    try {
        if (!body) throw std::invalid_argument("No content to map: body is null");
        auto data = json::parseObjectStrings(*body);
        UrlCreation req;
        auto it = data.find("url");
        if (it != data.end()) req.setUrl(it->second);
        response.body = "{url: {" + req.url() + "}}";
        response.statusCode = 201;
    } catch (const std::exception& e) {
        response.body =
            std::string("Error whilst parsing body! err=[") + e.what() + "]";
        response.statusCode = 500;
    }
    return response;
}

}  // namespace register_svc
