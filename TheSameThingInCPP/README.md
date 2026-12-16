# TheSameThingInCPP

C++17 port of the Java Lambda services in `../services` (`goto.svc`, `register.svc`).
No third-party dependencies (own minimal JSON parser and test runner).

- `src/goto_handler.*` – GoTo handler; the IP lookup is injectable (default: `curl` to checkip.amazonaws.com)
- `src/register_handler.*`, `src/url_creation.*`, `src/json.*` – Register handler and model

## Tests and coverage (100% line coverage of `src/` required)

    make test       # build and run unit tests
    make coverage   # build with gcov, run tests, fail if any src line is uncovered

Requires g++ (gcov) and python3.
