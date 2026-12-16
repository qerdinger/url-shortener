# TheSameThingInPython

Python port of the Java Lambda services in `../services` (`goto.svc`, `register.svc`).

## Tests and coverage (100% required)

    pip install -r requirements-dev.txt
    python -m coverage run -m unittest discover -s tests -t .
    python -m coverage report
