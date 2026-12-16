"""Register Lambda handler (port of register.App)."""

import json

from register_svc.models.url_creation import UrlCreation

HEADERS = {"Content-Type": "application/json", "X-Custom-Header": "application/json"}


def handler(event, context=None):
    response = {"headers": dict(HEADERS)}
    try:
        data = json.loads(event.get("body"))
        req = UrlCreation()
        if "url" in data:
            req.set_url(data["url"])
        response["body"] = "{" + "url: {%s}" % req.url + "}"
        response["statusCode"] = 201
    except Exception as e:  # noqa: BLE001 - mirrors the Java catch-all
        response["body"] = f"Error whilst parsing body! err=[{e}]"
        response["statusCode"] = 500
    return response
