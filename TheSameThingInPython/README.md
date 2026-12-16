# TheSameThingInPython

Python port of the Java Lambda services in `../services` (`goto.svc`, `register.svc`).

## Tests and coverage (100% required)

    pip install -r requirements-dev.txt
    python -m coverage run -m unittest discover -s tests -t .
    python -m coverage report

## Suites

    python -m unittest discover -s tests -t .                      # all: unit, regression, stress
    python -m unittest discover -s tests/regression -t .           # regression only
    python -m unittest discover -s tests/stress -t .               # stress only
    python -m benchmarks.bench                                     # benchmarks
