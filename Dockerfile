# Linux build host for q3.py: Python 3, host cc, SH-4 binutils and 32-bit libs for Wibo.
# SHC and Wibo need x86, so an ARM host must emulate it.
FROM --platform=linux/amd64 python:3.12-slim-bookworm
RUN dpkg --add-architecture i386 && apt-get update \
 && apt-get install -y --no-install-recommends gcc libc6-dev make git ca-certificates libc6:i386 binutils-sh4-linux-gnu \
 && rm -rf /var/lib/apt/lists/*
WORKDIR /work
ENTRYPOINT ["python3", "q3.py"]
