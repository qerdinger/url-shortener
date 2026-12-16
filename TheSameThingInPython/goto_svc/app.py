"""GoTo Lambda handler (port of gotosvc.App)."""

from urllib.request import urlopen

HEADERS = {"Content-Type": "application/json", "X-Custom-Header": "application/json"}
CHECKIP_URL = "https://checkip.amazonaws.com"


def get_page_contents(address):
    with urlopen(address) as resp:  # noqa: S310 - fixed https URL
        return "\n".join(resp.read().decode("utf-8").splitlines())


def handler(event=None, context=None):
    response = {"headers": dict(HEADERS)}
    try:
        contents = get_page_contents(CHECKIP_URL)
        response["body"] = '{ "message": "hello world", "location": "%s" }' % contents
        response["statusCode"] = 200
    except OSError:
        response["body"] = "{}"
        response["statusCode"] = 500
    return response
