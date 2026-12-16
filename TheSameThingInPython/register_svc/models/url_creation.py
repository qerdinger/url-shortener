from urllib.parse import urlparse

_SCHEMES = {"http", "https", "ftp", "file", "jar", "mailto"}


class UrlCreation:
    """Python port of register.models.UrlCreation."""

    def __init__(self):
        self._url = None

    @property
    def url(self):
        if self._url is None:
            raise AttributeError("url is not set")
        return self._url

    def set_url(self, url):
        try:
            parsed = urlparse(url)
            valid = parsed.scheme in _SCHEMES and (parsed.netloc or parsed.path)
            if not valid or " " in url:
                raise ValueError(url)
        except (ValueError, AttributeError, TypeError):
            raise ValueError("Cannot be parsed to URL") from None
        self._url = url

    def __str__(self):
        return f"UrlCreation{{url='{self._url}'}}"
