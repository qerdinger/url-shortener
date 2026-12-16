"""Lambda handler for the goto service (port of goto.App)."""
import urllib.request

CHECK_IP_URL = "https://checkip.amazonaws.com"


def get_page_contents(address):
    with urllib.request.urlopen(address) as resp:
        return "\n".join(resp.read().decode("utf-8").splitlines())


def lambda_handler(event, context=None):
    headers = {
        "Content-Type": "application/json",
        "X-Custom-Header": "application/json",
    }
    try:
        contents = get_page_contents(CHECK_IP_URL)
        output = '{ "message": "hello world", "location": "%s" }' % contents
        return {"statusCode": 200, "headers": headers, "body": output}
    except OSError:
        return {"statusCode": 500, "headers": headers, "body": "{}"}
