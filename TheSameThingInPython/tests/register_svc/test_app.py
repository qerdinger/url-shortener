import json
import unittest

from register_svc import app
from register_svc.models.url_creation import UrlCreation


def call(body):
    return app.handler({"body": body}, None)


class RegisterAppTest(unittest.TestCase):
    def test_valid_url(self):
        r = call(json.dumps({"url": "https://example.com/path?q=1"}))
        self.assertEqual(r["statusCode"], 201)
        self.assertEqual(r["headers"]["Content-Type"], "application/json")
        self.assertIn("https://example.com/path?q=1", r["body"])

    def test_invalid_url(self):
        r = call('{"url": "not a url"}')
        self.assertEqual(r["statusCode"], 500)
        self.assertIn("Error whilst parsing body", r["body"])

    def test_malformed_json(self):
        self.assertEqual(call("{not json")["statusCode"], 500)

    def test_missing_body(self):
        self.assertEqual(call(None)["statusCode"], 500)

    def test_empty_object(self):
        self.assertEqual(call("{}")["statusCode"], 500)


class UrlCreationTest(unittest.TestCase):
    def test_set_and_get(self):
        u = UrlCreation()
        u.set_url("http://a.b/c")
        self.assertEqual(u.url, "http://a.b/c")
        self.assertEqual(repr(u), "UrlCreation{url='http://a.b/c'}")

    def test_unset_repr(self):
        self.assertEqual(repr(UrlCreation()), "UrlCreation{url='None'}")

    def test_unset_url_raises(self):
        with self.assertRaises(AttributeError):
            UrlCreation().url

    def test_invalid_values(self):
        for bad in ["not a url", "nohost", "http://", "http://a b", 5, None]:
            with self.subTest(bad=bad):
                with self.assertRaisesRegex(ValueError, "Cannot be parsed to URL"):
                    UrlCreation().set_url(bad)
