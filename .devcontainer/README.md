# Clang development container

1. Start Docker Desktop using Linux containers.
2. Install the **Dev Containers** extension in VS Code (`ms-vscode-remote.remote-containers`).
3. Open this project in VS Code and run **Dev Containers: Reopen in Container**
   from the command palette.
4. In the container terminal, run:

   ```sh
   cmake --preset container
   cmake --build --preset container-debug
   ctest --test-dir build/container -C Debug --output-on-failure
   ```

For a release build, use `cmake --build --preset container-release`.
In CMake Tools, select the `container` configure preset.

The container provides Clang, clangd, Neovim, Ninja, CMake 3.31.6, and vcpkg.
`VCPKG_ROOT` is set inside the container; no host environment variable is needed.
Configuration installs the dependencies from `vcpkg.json`, including GoogleTest.
The first image build and configuration require internet access.

Linux builds use `build/container`, separate from the Windows `build/clang` directory.
The vcpkg checkout is pinned by `VCPKG_REF` in the Dockerfile.
After changing the Dockerfile, run **Dev Containers: Rebuild Container**.

## Neovim (without VS Code)

Install the Dev Container CLI on the host (requires Node.js):

```sh
npm install -g @devcontainers/cli
```

From the project directory, start Docker Desktop and run:

```sh
devcontainer up --workspace-folder . --remove-existing-container
devcontainer exec --workspace-folder . nvim .
```

The first command recreates an existing project container to pick up Dockerfile
changes. Files in the mounted project persist; keep any other work outside the
container before recreating it. For subsequent starts, omit
`--remove-existing-container`.

Build and test using the commands above from Neovim's `:terminal`.
Neovim uses Ubuntu's packaged version and starts without your host configuration.

For C++ language support, configure your Neovim LSP client to launch `clangd`
with `--compile-commands-dir=build/container`, and generate its compilation database:

```sh
devcontainer exec --workspace-folder . cmake --preset container -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```
