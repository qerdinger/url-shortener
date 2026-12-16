import unittest
from unittest import mock

from register.models.url_creation import UrlCreation


class UrlCreationTest(unittest.TestCase):
    def test_set_url_parses_valid_url(self):
        creation = UrlCreation()
        creation.set_url("https://example.com/a")
        self.assertEqual("https://example.com/a", creation.get_url())

    def test_rejects_syntax_error(self):
        with self.assertRaises(Exception) as ctx:
            UrlCreation().set_url("not a url")
        self.assertEqual("Cannot be parsed to URL", str(ctx.exception))

    def test_rejects_missing_scheme(self):
        with self.assertRaises(Exception) as ctx:
            UrlCreation().set_url("example.com/a")
        self.assertEqual("Cannot be parsed to URL", str(ctx.exception))

    def test_rejects_non_string(self):
        with self.assertRaises(Exception) as ctx:
            UrlCreation().set_url(42)
        self.assertEqual("Cannot be parsed to URL", str(ctx.exception))

    def test_rejects_value_error_from_parser(self):
        with mock.patch("register.models.url_creation.urlparse", side_effect=ValueError):
            with self.assertRaises(Exception) as ctx:
                UrlCreation().set_url("http://[bad")
        self.assertEqual("Cannot be parsed to URL", str(ctx.exception))

    def test_str_contains_url(self):
        creation = UrlCreation()
        creation.set_url("https://example.com")
        self.assertIn("https://example.com", str(creation))


if __name__ == "__main__":
    unittest.main()
