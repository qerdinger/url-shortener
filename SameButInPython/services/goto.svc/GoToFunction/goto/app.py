import json
import urllib.request

HEADERS = {
    "Content-Type": "application/json",
    "X-Custom-Header": "application/json",
}


def get_page_contents(address):
    with urllib.request.urlopen(address, timeout=10) as resp:
        return resp.read().decode("utf-8").strip()


def handler(event, context):
    """Handler for requests to Lambda function."""
    try:
        location = get_page_contents("https://checkip.amazonaws.com")
        body = json.dumps({"message": "hello world", "location": location})
        return {"statusCode": 200, "headers": dict(HEADERS), "body": body}
    except OSError:
        return {"statusCode": 500, "headers": dict(HEADERS), "body": "{}"}
