import io
import unittest
from unittest import mock
from urllib.error import URLError

from goto_svc import app


class GoToTest(unittest.TestCase):
    def test_get_page_contents(self):
        with mock.patch("urllib.request.urlopen", return_value=io.BytesIO(b"1.2.3.4")) as m:
            self.assertEqual(app.get_page_contents("x"), "1.2.3.4")
            m.assert_called_once_with("x")

    def test_success(self):
        with mock.patch.object(app, "get_page_contents", return_value="1.2.3.4"):
            r = app.handle_request({})
        self.assertEqual(r["statusCode"], 200)
        self.assertIn('"location": "1.2.3.4"', r["body"])
        self.assertEqual(r["headers"]["Content-Type"], "application/json")

    def test_failure(self):
        with mock.patch.object(app, "get_page_contents", side_effect=URLError("x")):
            r = app.handle_request()
        self.assertEqual(r["statusCode"], 500)
        self.assertEqual(r["body"], "{}")


if __name__ == "__main__":
    unittest.main()
