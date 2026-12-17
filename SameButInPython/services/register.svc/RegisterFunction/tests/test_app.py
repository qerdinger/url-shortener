import unittest

from register.app import handler


def call(body):
    return handler({"body": body}, None)


class AppTest(unittest.TestCase):
    def test_valid_url_returns_201(self):
        r = call('{"url": "https://example.com/path?q=1"}')
        self.assertEqual(201, r["statusCode"])
        self.assertEqual("application/json", r["headers"]["Content-Type"])
        self.assertIn("https://example.com/path?q=1", r["body"])

    def test_invalid_url_returns_500(self):
        r = call('{"url": "not a url"}')
        self.assertEqual(500, r["statusCode"])
        self.assertIn("Error whilst parsing body", r["body"])

    def test_malformed_json_returns_500(self):
        self.assertEqual(500, call("{not json")["statusCode"])

    def test_missing_body_returns_500(self):
        self.assertEqual(500, call(None)["statusCode"])

    def test_empty_object_returns_500(self):
        self.assertEqual(500, call("{}")["statusCode"])


if __name__ == "__main__":
    unittest.main()
