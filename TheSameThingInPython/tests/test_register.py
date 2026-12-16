import json

import pytest

from register_svc.app import lambda_handler
from register_svc.models import UrlCreation


def test_valid_url():
    r = lambda_handler({"body": json.dumps({"url": "https://example.com/a"})})
    assert r["statusCode"] == 201
    assert r["body"] == "{url: {https://example.com/a}}"
    assert r["headers"]["Content-Type"] == "application/json"


def test_invalid_url():
    r = lambda_handler({"body": json.dumps({"url": "nope"})}, None)
    assert r["statusCode"] == 500
    assert "Cannot be parsed to URL" in r["body"]


def test_missing_body():
    assert lambda_handler({})["statusCode"] == 500


def test_bad_json():
    assert lambda_handler({"body": "{"})["statusCode"] == 500


def test_non_string_url():
    assert lambda_handler({"body": '{"url": 5}'})["statusCode"] == 500


def test_model():
    m = UrlCreation()
    assert m.url is None
    assert str(m) == "UrlCreation{url='None'}"
    m.set_url("http://a.b")
    assert m.url == m.get_url() == "http://a.b"
    assert str(m) == "UrlCreation{url='http://a.b'}"
    with pytest.raises(ValueError):
        m.set_url("")
    with pytest.raises(ValueError):
        m.set_url(None)
    with pytest.raises(ValueError):
        m.set_url("http://[bad")
