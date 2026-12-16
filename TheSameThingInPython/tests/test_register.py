import unittest

from register_svc.app import handle_request
from register_svc.models.url_creation import UrlCreation


def call(body):
    return handle_request({"body": body})


class AppTest(unittest.TestCase):
    def test_valid_url_returns_201(self):
        r = call('{"url": "https://example.com/path?q=1"}')
        self.assertEqual(r["statusCode"], 201)
        self.assertEqual(r["headers"]["Content-Type"], "application/json")
        self.assertIn("https://example.com/path?q=1", r["body"])

    def test_invalid_url_returns_500(self):
        r = call('{"url": "not a url"}')
        self.assertEqual(r["statusCode"], 500)
        self.assertIn("Error whilst parsing body", r["body"])

    def test_malformed_json_returns_500(self):
        self.assertEqual(call("{not json")["statusCode"], 500)

    def test_missing_body_returns_500(self):
        self.assertEqual(handle_request({})["statusCode"], 500)

    def test_empty_object_returns_500(self):
        self.assertEqual(call("{}")["statusCode"], 500)


class UrlCreationTest(unittest.TestCase):
    def test_set_and_get(self):
        u = UrlCreation()
        u.set_url("http://a.com")
        self.assertEqual(u.url, "http://a.com")
        self.assertEqual(str(u), "UrlCreation{url='http://a.com'}")

    def test_unset_raises(self):
        with self.assertRaises(AttributeError):
            UrlCreation().url

    def test_bad_values(self):
        for bad in ["not a url", "foo://x.com", "http://", "", None, 5, "http://[bad"]:
            with self.assertRaises(ValueError, msg=repr(bad)):
                UrlCreation().set_url(bad)


if __name__ == "__main__":
    unittest.main()
