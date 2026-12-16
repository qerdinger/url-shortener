"""Model for a URL creation request (port of register.models.UrlCreation)."""

from urllib.parse import urlsplit


class UrlCreation:
    def __init__(self):
        self._url = None

    @property
    def url(self):
        # Mirrors Java's url.toString(): fails if url was never set.
        return self._url.geturl()

    def set_url(self, url):
        try:
            parts = urlsplit(url)
            if (
                not parts.scheme
                or not parts.netloc
                or any(c.isspace() for c in url)
            ):
                raise ValueError(url)
            self._url = parts
        except (ValueError, TypeError, AttributeError):
            raise ValueError("Cannot be parsed to URL") from None

    def __repr__(self):
        return f"UrlCreation{{url='{self._url.geturl() if self._url else None}'}}"
