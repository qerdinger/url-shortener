"""Lambda handler (port of ``register.App``)."""

import json

from register.models.url_creation import UrlCreation

HEADERS = {
    "Content-Type": "application/json",
    "X-Custom-Header": "application/json",
}


def handle_request(event, context=None):
    """Handle an API Gateway proxy event and return a proxy response dict."""
    response = {"headers": dict(HEADERS)}
    try:
        data = json.loads(event.get("body"))
        creation = UrlCreation()
        creation.set_url(data["url"])
        response["body"] = "{url: {%s}}" % creation.get_url()
        response["statusCode"] = 201
    except Exception as e:
        response["body"] = "Error whilst parsing body! err=[%s]" % e
        response["statusCode"] = 500
    return response
