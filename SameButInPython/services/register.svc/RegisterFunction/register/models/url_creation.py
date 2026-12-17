from urllib.parse import urlparse


class UrlCreation:
    """Validated URL creation request."""

    def __init__(self, url):
        self._url = self._parse(url)

    @staticmethod
    def _parse(url):
        if not isinstance(url, str) or any(c.isspace() for c in url):
            raise ValueError("Cannot be parsed to URL")
        parsed = urlparse(url)
        if not parsed.scheme or not parsed.netloc:
            raise ValueError("Cannot be parsed to URL")
        return url

    @property
    def url(self):
        return self._url

    @classmethod
    def from_json(cls, data):
        if not isinstance(data, dict) or "url" not in data:
            raise ValueError("url is missing")
        return cls(data["url"])

    def __repr__(self):
        return f"UrlCreation(url={self._url!r})"
