FROM mcr.microsoft.com/devcontainers/base:ubuntu-24.04

ARG VCPKG_REF=2025.02.14
ARG NEOVIM_VERSION=v0.11.5
ARG NVIM_CONFIG_REF=a1b9c70ab26758abfe9bd65905c3d07d95f146f9

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    ca-certificates \
    clang \
    clang-format \
    clang-tools-18 \
    clangd \
    curl \
    git \
    fd-find \
    ninja-build \
    pkg-config \
    python3-venv \
    ripgrep \
    tar \
    unzip \
    zip \
    && rm -rf /var/lib/apt/lists/*

RUN case "$(dpkg --print-architecture)" in \
      amd64) arch=x86_64 ;; \
      arm64) arch=arm64 ;; \
      *) exit 1 ;; \
    esac \
    && curl -fsSL "https://github.com/neovim/neovim/releases/download/${NEOVIM_VERSION}/nvim-linux-${arch}.tar.gz" \
      -o /tmp/neovim.tar.gz \
    && mkdir -p /opt/neovim \
    && tar -xzf /tmp/neovim.tar.gz -C /opt/neovim --strip-components=1 \
    && rm /tmp/neovim.tar.gz \
    && ln -s /opt/neovim/bin/nvim /usr/local/bin/nvim \
    && ln -s /usr/bin/fdfind /usr/local/bin/fd

# Ubuntu's packaged CMake is older than this project's minimum version.
RUN python3 -m venv /opt/cmake \
    && /opt/cmake/bin/pip install --no-cache-dir cmake==3.31.6

ENV VCPKG_ROOT=/opt/vcpkg
ENV PATH="/opt/cmake/bin:/opt/vcpkg:${PATH}"
ENV CC=clang
ENV CXX=clang++

RUN git clone --branch "${VCPKG_REF}" --depth 1 \
    https://github.com/microsoft/vcpkg.git "${VCPKG_ROOT}" \
    && "${VCPKG_ROOT}/bootstrap-vcpkg.sh" -disableMetrics \
    && chown -R vscode:vscode "${VCPKG_ROOT}"

USER vscode
RUN git clone https://github.com/ADQSoftware/nvim-cpp-cmake-config.git /home/vscode/.config/nvim \
    && git -C /home/vscode/.config/nvim checkout "${NVIM_CONFIG_REF}" \
    && sed -i 's|C:/Program Files/LLVM/bin/clang-format.exe|clang-format|g' \
      /home/vscode/.config/nvim/lua/configs/conform.lua

RUN nvim --headless "+Lazy! restore" +qa
USER root
