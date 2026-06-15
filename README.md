# Containers Under the Hood

> A minimalistic implementation of containers in C

A minimalistic implementation of container technology in Linux. This project focuses on the underlying concepts of containers from a Linux perspective and does not include any CLI for use as a container runtime engine.

---

## Concepts Covered

This project mainly focuses on understanding:

1. **Host Namespaces** — Providing a different view of the system to the containerized process.

2. **PID Namespaces** — Providing a different view of the process tree to the containerized process. PID 1 appears to be the first process in the container but is actually just another process on the host.

3. **Mount Points & Filesystem Isolation** — A complete filesystem is provided as a directory on the host and made the root for the containerized process using the `chroot` system call.

---

## Prerequisites

> **Windows users:** Install WSL2 first before proceeding.

```powershell
wsl --install
```

This installs an Ubuntu distribution. Run all subsequent commands inside the WSL terminal.

---

## Setup

**1. Clone the repository**

```bash
git clone <repository-url>
cd <repository-folder>
```

**2. Compile and run**

```bash
gcc container.c -o container && ./container
```

Or run the pre-built executable directly:

```bash
./container
```

---

## Usage

Once running, you are inside the container. You can verify this by checking the hostname or inspecting the running processes:

```bash
hostname
ps aux
```

---

## Notes

- This is an educational project focused on Linux internals.
- No container runtime CLI is provided.
- Requires a Linux environment (or WSL2 on Windows).
- Make sure you run it as root user.