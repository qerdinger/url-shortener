"""Lambda handler for the register service (port of register.App)."""
import json

from register_svc.models import UrlCreation


def lambda_handler(event, context=None):
    headers = {
        "Content-Type": "application/json",
        "X-Custom-Header": "application/json",
    }
    try:
        data = json.loads(event.get("body"))
        req = UrlCreation()
        req.set_url(data["url"])
        return {
            "statusCode": 201,
            "headers": headers,
            "body": "{url: {%s}}" % req.get_url(),
        }
    except Exception as e:
        return {
            "statusCode": 500,
            "headers": headers,
            "body": "Error whilst parsing body! err=[%s]" % e,
        }
