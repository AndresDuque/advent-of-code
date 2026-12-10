FROM mcr.microsoft.com/devcontainers/base:ubuntu-24.04

ARG VCPKG_REF=2025.02.14

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    ca-certificates \
    clang \
    clangd \
    curl \
    git \
    neovim \
    ninja-build \
    pkg-config \
    python3-venv \
    tar \
    unzip \
    zip \
    && rm -rf /var/lib/apt/lists/*

# Ubuntu's packaged CMake is older than this project's minimum version.
RUN python3 -m venv /opt/cmake \
    && /opt/cmake/bin/pip install --no-cache-dir cmake==3.31.6

ENV VCPKG_ROOT=/opt/vcpkg
ENV PATH="/opt/cmake/bin:/opt/vcpkg:${PATH}"

RUN git clone --branch "${VCPKG_REF}" --depth 1 \
    https://github.com/microsoft/vcpkg.git "${VCPKG_ROOT}" \
    && "${VCPKG_ROOT}/bootstrap-vcpkg.sh" -disableMetrics \
    && chown -R vscode:vscode "${VCPKG_ROOT}"
