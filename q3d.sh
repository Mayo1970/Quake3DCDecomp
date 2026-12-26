#!/bin/sh
# Run q3.py inside the shared q3dc container with the project and disc mounted.
exec "$(dirname "$0")/dk.sh" python3 q3.py "$@"
