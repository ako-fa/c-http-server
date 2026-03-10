# syntax=docker/dockerfile:1

FROM debian:bookworm-slim

RUN apt-get update && apt-get install -y --no-install-recommends \
    curl \
    gcc \
    libc6-dev \
    make \
    net-tools \
    vim \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace/src

EXPOSE 8080

CMD ["bash"]
