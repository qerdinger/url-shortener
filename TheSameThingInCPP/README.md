# TheSameThingInCPP

C++17 port of the Java Lambda services in `../services` (`goto.svc`, `register.svc`),
mirroring `../TheSameThingInPython`. Handlers are plain functions (no AWS runtime
wiring); `goto_svc` fetches the page through a shell command (`curl` by default).

## Tests and coverage (100% line coverage required)

Needs `g++` (with `gcov`) and `make`; no third-party libraries.

    make test        # build + run unit tests
    make coverage    # clean build, run tests, fail unless all sources are 100%
