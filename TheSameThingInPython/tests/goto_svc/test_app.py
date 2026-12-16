import unittest
from unittest.mock import MagicMock, patch
from urllib.error import URLError

from goto_svc import app


class GoToTest(unittest.TestCase):
    def test_get_page_contents_normalises_line_endings(self):
        resp = MagicMock()
        resp.read.return_value = b"1.2.3.4\r\n"
        resp.__enter__.return_value = resp
        with patch("goto_svc.app.urlopen", return_value=resp) as op:
            self.assertEqual(app.get_page_contents("http://x"), "1.2.3.4")
        op.assert_called_once_with("http://x")

    def test_success(self):
        with patch("goto_svc.app.get_page_contents", return_value="1.2.3.4"):
            r = app.handler({}, None)
        self.assertEqual(r["statusCode"], 200)
        self.assertEqual(r["headers"]["Content-Type"], "application/json")
        self.assertEqual(
            r["body"], '{ "message": "hello world", "location": "1.2.3.4" }'
        )

    def test_io_error(self):
        with patch("goto_svc.app.get_page_contents", side_effect=URLError("down")):
            r = app.handler()
        self.assertEqual(r["statusCode"], 500)
        self.assertEqual(r["body"], "{}")


if __name__ == "__main__":
    unittest.main()
