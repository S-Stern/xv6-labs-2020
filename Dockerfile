
FROM debian:bullseye-slim

ENV DEBIAN_FRONTEND=noninteractive

RUN echo 'deb http://archive.debian.org/debian bullseye main' > /etc/apt/sources.list \
    && echo 'deb http://archive.debian.org/debian-security bullseye-security main' >> /etc/apt/sources.list \
    && echo 'Acquire::Check-Valid-Until "false";' > /etc/apt/apt.conf.d/99no-check-valid \
    && apt-get update \
    && apt-get install -y --no-install-recommends \
       binutils-riscv64-linux-gnu \
       build-essential \
       ca-certificates \
       clangd \
       gcc-riscv64-linux-gnu \
       gdb-multiarch \
       git \
       make \
       python \
       qemu-system-misc \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /work

CMD ["/bin/bash"]
