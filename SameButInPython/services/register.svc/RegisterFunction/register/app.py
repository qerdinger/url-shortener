import json

from register.models.url_creation import UrlCreation

HEADERS = {
    "Content-Type": "application/json",
    "X-Custom-Header": "application/json",
}


def handler(event, context):
    """Handler for requests to Lambda function."""
    try:
        req = UrlCreation.from_json(json.loads(event.get("body")))
        return {
            "statusCode": 201,
            "headers": dict(HEADERS),
            "body": json.dumps({"url": req.url}),
        }
    except Exception as e:
        return {
            "statusCode": 500,
            "headers": dict(HEADERS),
            "body": f"Error whilst parsing body! err=[{e}]",
        }
