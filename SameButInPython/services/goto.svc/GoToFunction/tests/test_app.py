import json
import unittest
from unittest import mock

from goto import app


class AppTest(unittest.TestCase):
    def test_success(self):
        with mock.patch.object(app, "get_page_contents", return_value="1.2.3.4"):
            r = app.handler({}, None)
        self.assertEqual(200, r["statusCode"])
        self.assertEqual("1.2.3.4", json.loads(r["body"])["location"])

    def test_failure(self):
        with mock.patch.object(app, "get_page_contents", side_effect=OSError):
            r = app.handler({}, None)
        self.assertEqual(500, r["statusCode"])


if __name__ == "__main__":
    unittest.main()
