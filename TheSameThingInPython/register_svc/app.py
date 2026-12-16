import json

from .models.url_creation import UrlCreation

HEADERS = {"Content-Type": "application/json", "X-Custom-Header": "application/json"}


def handle_request(event, context=None):
    """Lambda handler: registers a URL from the JSON body."""
    response = {"headers": dict(HEADERS)}
    try:
        data = json.loads(event.get("body"))
        creation = UrlCreation()
        creation.set_url(data["url"])
        response["statusCode"] = 201
        response["body"] = "{" + "url: {%s}" % creation.url + "}"
    except Exception as e:  # mirrors the Java catch-all
        response["statusCode"] = 500
        response["body"] = f"Error whilst parsing body! err=[{e}]"
    return response
