# TheSameThingInPython

Python port of `services/register.svc` and `services/goto.svc` (Lambda handlers).

Run tests: `python3 -m unittest discover -s . -t .`
With coverage (needs `pip install coverage`): `coverage run --branch -m unittest discover -s . -t . && coverage report --fail-under=100`
