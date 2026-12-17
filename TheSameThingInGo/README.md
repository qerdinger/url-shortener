# TheSameThingInGo

Go port of the Java `services/register.svc` and `services/goto.svc` lambdas (standard library only).

- `register/models`: `UrlCreation`, validates that the JSON `url` is an absolute URL.
- `register`: handler returning 201 with the URL, or 500 on any parse error.
- `gotosvc`: handler that fetches `https://checkip.amazonaws.com` and returns 200, or 500 on failure.

Run tests with 100% coverage check:

    go test -coverprofile=cover.out ./... && go tool cover -func=cover.out
