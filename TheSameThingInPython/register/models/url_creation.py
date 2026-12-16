"""Model for a URL creation request (port of ``register.models.UrlCreation``)."""

from urllib.parse import urlparse


class UrlCreation:
    """Holds a validated absolute URL."""

    def __init__(self):
        self._url = None

    def get_url(self):
        """Return the URL as a string.

        Raises ``AttributeError`` if the URL was never set (the Java version
        raises ``NullPointerException`` in the same situation).
        """
        return str(self._url)

    def set_url(self, url):
        """Parse and store ``url``.

        Raises ``Exception("Cannot be parsed to URL")`` if the value is not an
        absolute URL with a scheme and a host.
        """
        if not isinstance(url, str):
            raise Exception("Cannot be parsed to URL")
        try:
            parsed = urlparse(url)
            valid = (
                bool(parsed.scheme)
                and bool(parsed.netloc)
                and not any(c.isspace() for c in url)
            )
        except ValueError:
            valid = False
        if not valid:
            raise Exception("Cannot be parsed to URL")
        self._url = url

    def __str__(self):
        return "UrlCreation{url='%s'}" % self._url
