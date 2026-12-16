"""Models for the register service."""
from urllib.parse import urlparse


class UrlCreation:
    """Holds a validated URL (port of register.models.UrlCreation)."""

    def __init__(self):
        self._url = None

    @property
    def url(self):
        return self._url

    def get_url(self):
        return self._url

    def set_url(self, url):
        parsed = None
        try:
            parsed = urlparse(url)
            valid = bool(parsed.scheme) and bool(parsed.netloc)
        except (AttributeError, TypeError, ValueError):
            valid = False
        if not valid:
            raise ValueError("Cannot be parsed to URL")
        self._url = url

    def __str__(self):
        return "UrlCreation{url='%s'}" % self._url
