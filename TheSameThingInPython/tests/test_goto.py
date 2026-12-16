from unittest import mock

from goto_svc import app


class FakeResp:
    def __init__(self, data):
        self._data = data

    def read(self):
        return self._data

    def __enter__(self):
        return self

    def __exit__(self, *a):
        return False


def test_get_page_contents():
    with mock.patch("urllib.request.urlopen", return_value=FakeResp(b"1.2.3.4\n")) as m:
        assert app.get_page_contents("http://x") == "1.2.3.4"
        m.assert_called_once_with("http://x")


def test_handler_ok():
    with mock.patch.object(app, "get_page_contents", return_value="1.2.3.4"):
        r = app.lambda_handler({}, None)
    assert r["statusCode"] == 200
    assert r["body"] == '{ "message": "hello world", "location": "1.2.3.4" }'


def test_handler_error():
    with mock.patch.object(app, "get_page_contents", side_effect=OSError("boom")):
        r = app.lambda_handler({})
    assert r["statusCode"] == 500
    assert r["body"] == "{}"
