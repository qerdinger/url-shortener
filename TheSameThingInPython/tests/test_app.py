import unittest

from register.app import handle_request


def call(body):
    return handle_request({"body": body}, None)


class AppTest(unittest.TestCase):
    def test_valid_url_returns_201(self):
        result = call('{"url": "https://example.com/path?q=1"}')
        self.assertEqual(201, result["statusCode"])
        self.assertEqual("application/json", result["headers"]["Content-Type"])
        self.assertIn("https://example.com/path?q=1", result["body"])

    def test_invalid_url_returns_500(self):
        result = call('{"url": "not a url"}')
        self.assertEqual(500, result["statusCode"])
        self.assertIn("Error whilst parsing body", result["body"])

    def test_malformed_json_returns_500(self):
        self.assertEqual(500, call("{not json")["statusCode"])

    def test_missing_body_returns_500(self):
        self.assertEqual(500, call(None)["statusCode"])

    def test_empty_object_returns_500(self):
        self.assertEqual(500, call("{}")["statusCode"])

    def test_default_context(self):
        self.assertEqual(201, handle_request({"body": '{"url": "http://a.io"}'})["statusCode"])


if __name__ == "__main__":
    unittest.main()
