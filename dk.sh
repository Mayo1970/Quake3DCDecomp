#!/bin/sh
# Run a command in one long-lived q3dc container; it starts on first use. Stop: docker rm -f q3dc-dev
export MSYS_NO_PATHCONV=1
# Docker Desktop needs the Windows path that pwd -W prints in Git Bash.
R=$(cd "$(dirname "$0")" && { pwd -W 2>/dev/null || pwd; }) || exit 1
disc="${R%/*}/Q3A"; [ -d "$disc" ] || disc=
if [ "$(docker inspect -f '{{.State.Running}}' q3dc-dev 2>/dev/null)" != "true" ]; then
  docker rm -f q3dc-dev >/dev/null 2>&1
  docker run -d --name q3dc-dev --shm-size=1g --entrypoint sleep -v "$R:/work" ${disc:+-v "$disc:/disc:ro"} -v katana-shc:/opt/katana-shc:ro -v katana-net104:/opt/katana-net104:ro q3dc infinity >/dev/null || exit 1
fi
exec docker exec -w /work q3dc-dev "$@"
