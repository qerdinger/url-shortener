"""Stress tests: many calls, concurrency and large inputs."""

import json
import unittest
from concurrent.futures import ThreadPoolExecutor
from unittest.mock import patch

from goto_svc import app as goto
from register_svc import app as register


class StressTest(unittest.TestCase):
    def test_register_many_sequential(self):
        for i in range(20000):
            r = register.handler({"body": json.dumps({"url": f"http://h{i}.io/p"})})
            self.assertEqual(r["statusCode"], 201)

    def test_register_concurrent(self):
        def one(i):
            return register.handler({"body": json.dumps({"url": f"https://h{i}.io"})})

        with ThreadPoolExecutor(max_workers=32) as ex:
            results = list(ex.map(one, range(5000)))
        for i, r in enumerate(results):
            self.assertEqual(r["body"], "{url: {https://h%d.io}}" % i)

    def test_register_huge_url(self):
        url = "http://example.com/" + "a" * 1_000_000
        r = register.handler({"body": json.dumps({"url": url})})
        self.assertEqual(r["statusCode"], 201)
        self.assertEqual(len(r["body"]), len(url) + len("{url: {}}"))

    def test_register_deeply_nested_json_does_not_crash(self):
        body = "[" * 100000 + "]" * 100000
        self.assertEqual(register.handler({"body": body})["statusCode"], 500)

    def test_goto_concurrent(self):
        with patch("goto_svc.app.get_page_contents", return_value="1.1.1.1"):
            with ThreadPoolExecutor(max_workers=32) as ex:
                results = list(ex.map(lambda _: goto.handler(), range(5000)))
        self.assertTrue(all(r["statusCode"] == 200 for r in results))


if __name__ == "__main__":
    unittest.main()
