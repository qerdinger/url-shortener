# TheSameThingInPython

A Python port of the `register.svc` service (`services/register.svc`). It
exposes the same behaviour as the Java Lambda: accept an API Gateway `POST
/register/` event whose body is `{"url": "<absolute url>"}` and answer with
the registered URL.

## Layout

| Path | Java counterpart | Purpose |
| --- | --- | --- |
| `register/app.py` | `register.App` | Lambda handler `handle_request(event, context)` |
| `register/models/url_creation.py` | `register.models.UrlCreation` | URL validation model |
| `tests/test_app.py` | `AppTest` | Handler tests |
| `tests/models/test_url_creation.py` | `UrlCreationTest` | Model tests |
| `events/event.json` | `events/event.json` | Sample invocation event |

## Behaviour

| Input body | Status | Body |
| --- | --- | --- |
| `{"url": "https://example.com"}` | 201 | `{url: {https://example.com}}` |
| invalid/relative URL, malformed JSON, missing body, missing `url` | 500 | `Error whilst parsing body! err=[...]` |

Responses carry `Content-Type` and `X-Custom-Header` set to
`application/json`, as in the Java service.

Lambda handler string: `register.app.handle_request`.

Notes on differences: Java's `URI`/`URL` parsing is replaced by
`urllib.parse.urlparse`; a URL is accepted if it has a scheme and a host and
contains no whitespace.

## Running the tests

Requires Python 3.9+ and `coverage` (`pip install coverage`).

```bash
cd TheSameThingInPython
python -m unittest discover -s tests -t .
```

## Coverage (100% required)

```bash
coverage run --branch -m unittest discover -s tests -t .
coverage report --fail-under=100
```

Configuration lives in `.coveragerc`; the check covers the `register`
package with branch coverage.
