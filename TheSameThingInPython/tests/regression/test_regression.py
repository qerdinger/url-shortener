"""Regression tests pinning the exact behaviour inherited from the Java services."""

import json
import unittest
from unittest.mock import patch
from urllib.error import URLError

from goto_svc import app as goto
from register_svc import app as register
from register_svc.models.url_creation import UrlCreation

HEADERS = {"Content-Type": "application/json", "X-Custom-Header": "application/json"}


class RegisterRegression(unittest.TestCase):
    def call(self, body):
        return register.handler({"body": body})

    def test_created_exact_body(self):
        r = self.call(json.dumps({"url": "https://example.com/a?b=1#c"}))
        self.assertEqual(r["statusCode"], 201)
        self.assertEqual(r["body"], "{url: {https://example.com/a?b=1#c}}")
        self.assertEqual(r["headers"], HEADERS)

    def test_missing_url_key_is_500(self):
        r = self.call("{}")
        self.assertEqual(r["statusCode"], 500)
        self.assertTrue(r["body"].startswith("Error whilst parsing body! err=["))

    def test_invalid_json_is_500(self):
        self.assertEqual(self.call("not json")["statusCode"], 500)

    def test_none_body_is_500(self):
        self.assertEqual(register.handler({})["statusCode"], 500)

    def test_bad_url_message(self):
        r = self.call(json.dumps({"url": "nope"}))
        self.assertEqual(r["statusCode"], 500)
        self.assertIn("Cannot be parsed to URL", r["body"])

    def test_non_string_url_rejected(self):
        self.assertEqual(self.call(json.dumps({"url": 5}))["statusCode"], 500)

    def test_whitespace_url_rejected(self):
        with self.assertRaises(ValueError):
            UrlCreation().set_url("http://a b")

    def test_repr(self):
        u = UrlCreation()
        self.assertEqual(repr(u), "UrlCreation{url='None'}")
        u.set_url("http://x.io")
        self.assertEqual(repr(u), "UrlCreation{url='http://x.io'}")

    def test_headers_not_shared_between_calls(self):
        r = self.call(json.dumps({"url": "http://x.io"}))
        r["headers"]["X"] = "y"
        self.assertEqual(self.call(json.dumps({"url": "http://x.io"}))["headers"], HEADERS)


class GotoRegression(unittest.TestCase):
    def test_ok(self):
        with patch("goto_svc.app.get_page_contents", return_value="9.9.9.9"):
            r = goto.handler()
        self.assertEqual(r["statusCode"], 200)
        self.assertEqual(json.loads(r["body"]), {"message": "hello world", "location": "9.9.9.9"})

    def test_failure(self):
        with patch("goto_svc.app.get_page_contents", side_effect=URLError("x")):
            r = goto.handler()
        self.assertEqual((r["statusCode"], r["body"]), (500, "{}"))
        self.assertEqual(r["headers"], HEADERS)


if __name__ == "__main__":
    unittest.main()
