import urllib.request
from urllib.error import URLError

CHECK_IP_URL = "https://checkip.amazonaws.com"
HEADERS = {"Content-Type": "application/json", "X-Custom-Header": "application/json"}


def get_page_contents(address):
    with urllib.request.urlopen(address) as page:
        return page.read().decode("utf-8")


def handle_request(event=None, context=None):
    response = {"headers": dict(HEADERS)}
    try:
        contents = get_page_contents(CHECK_IP_URL)
        response["statusCode"] = 200
        response["body"] = '{ "message": "hello world", "location": "%s" }' % contents
    except (URLError, OSError):
        response["statusCode"] = 500
        response["body"] = "{}"
    return response
