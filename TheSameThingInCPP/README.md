# TheSameThingInCPP

C++17 port of the Java Lambda services in `../services` (`goto.svc`, `register.svc`),
mirroring `../TheSameThingInPython`.

- `src/goto_svc.cpp` – GoTo handler (HTTP fetch is injected, so it is testable offline)
- `src/register_svc.cpp`, `url_creation.cpp`, `json.cpp` – Register handler, URL model, minimal JSON parser
- `src/main.cpp` – CLI entry point using libcurl (network; excluded from the coverage gate)

## Tests and coverage (100% required)

Needs only `g++` and `gcov` (tests use a tiny built-in runner, no gtest):

    make coverage

Run the app: `make && ./build/app goto` or `./build/app register '{"url":"https://example.com"}'`.
