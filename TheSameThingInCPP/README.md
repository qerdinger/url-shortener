# TheSameThingInCPP

C++17 port of the Java Lambda services in `../services` (`goto.svc`, `register.svc`).
No third-party libraries; `curl` is used at runtime by the default `goto` opener
(tests inject a fake opener, plus `file://` checks that need `curl` on PATH).

## Tests and coverage (100% required)

    cmake -S . -B build -DCOVERAGE=ON
    cmake --build build
    ctest --test-dir build --output-on-failure
    gcovr -r . --filter 'src/' --fail-under-line 100 --fail-under-branch 0 build

(`pip install gcovr` if missing.)
