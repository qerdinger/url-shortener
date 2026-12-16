"""Micro-benchmarks (stdlib timeit). Run from TheSameThingInPython: python -m benchmarks.bench"""

import json
import timeit
from unittest.mock import patch

from goto_svc import app as goto
from register_svc import app as register

N = 50000


def bench(name, fn, n=N):
    best = min(timeit.repeat(fn, number=n, repeat=3))
    print(f"{name:<28} {best / n * 1e6:9.2f} us/call  ({n / best:,.0f} calls/s)")


def main():
    ok = {"body": json.dumps({"url": "https://example.com/path?q=1"})}
    bad = {"body": "not json"}
    bench("register.handler (201)", lambda: register.handler(ok))
    bench("register.handler (500)", lambda: register.handler(bad))
    with patch("goto_svc.app.get_page_contents", return_value="1.2.3.4"):
        bench("goto.handler (200)", lambda: goto.handler())


if __name__ == "__main__":
    main()
