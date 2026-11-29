# Contributing

Focused fixes, documentation improvements, and educational enhancements are welcome. For substantial changes, open an issue first to discuss scope and QNX compatibility.

This project is a **simulation**, not a hardware controller or safety-critical implementation. Keep changes within that scope.

## Development setup

Fork and clone the repository, then create a topic branch:

```sh
git switch -c fix/short-description
```

Source builds require QNX Neutrino headers and a native QNX compiler or the licensed QNX Software Development Platform (SDP). Standard Linux GCC and a GitHub-hosted Ubuntu runner cannot compile the QNX IPC APIs.

For the existing x86-64 cross-compilation example, use an initialized SDP environment:

```sh
qcc -Vgcc_ntox86_64 -O2 -o robotic_control robotic_control.c
```

Choose the compiler target that matches your QNX target architecture. Transfer the resulting executable to that target and run:

```sh
./robotic_control
```

On a QNX target with native GCC, use the command in [README.md](README.md). Record the QNX/SDP version, compiler target, scheduling permissions, and program output when reporting results.

## Making changes

- Follow the surrounding C style and four-space indentation; use LF line endings.
- Keep timing, scheduling, IPC, and simulation changes focused and explain their implications.
- Update the README when commands, parameters, output, or requirements change.
- Do not commit generated binaries, core dumps, credentials, or proprietary QNX SDK files.
- Do not claim real-time guarantees based on example output or host-only checks.

## Validation

Check patch whitespace before submitting:

```sh
git diff --check
```

With Node.js 22 and npm available, run the same Markdown checks as CI:

```sh
npx --yes markdownlint-cli@0.50.1 README.md CONTRIBUTING.md .github/pull_request_template.md
```

For source changes, build and run on QNX. Confirm that progress is printed every 100 ticks, the loop stops after 500 control pulses, and normal completion releases the timer and IPC resources. Include failures or scheduling warnings rather than omitting them.

GitHub Actions checks Markdown and PR whitespace only. It does **not** compile the QNX source, emulate QNX IPC, or validate timing. If a QNX toolchain or target is unavailable, disclose that limitation in the PR instead of claiming a verified build or run.

## Pull requests and issues

Use the PR template to summarize the problem, validation, and compatibility impact. Avoid unrelated fixes and whole-file formatting. Use the bug-report or feature-request form for issues, and sanitize logs before sharing.

Contributions are made under the [MIT license](LICENSE). Retain third-party notices and do not redistribute proprietary QNX components.
