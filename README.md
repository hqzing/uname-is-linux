<div align="center">
<p>English | <a href="README.zh-CN.md">简体中文</a></p>
</div>

# uname-is-linux

`uname-is-linux` is an `LD_PRELOAD` shared library for Linux-compatible kernels. It makes `uname` report `Linux` as the kernel name, helping applications that fail when the kernel identifies itself differently.

## Build

With GCC:

```sh
gcc -fPIC -shared uname.c -o libuname.so
```

Or with Clang:

```sh
clang -fPIC -shared uname.c -o libuname.so
```

## Usage

Add the full path to `libuname.so` to the `LD_PRELOAD` environment variable so that the library is loaded by programs started afterwards:

```sh
export LD_PRELOAD="$HOME/uname-is-linux/libuname.so${LD_PRELOAD:+:$LD_PRELOAD}"

# Prints: Linux
uname
```

## Supported Kernels

### [Maestro](https://github.com/maestro-os/maestro)

Verified in a QEMU x86_64 environment. `uname -a` output:

```text
Before: maestro 0.1.0 x86_64 Linux
After: Linux 6.6.89 x86_64 Linux
```

### HongMeng

Verified in a HarmonyOS aarch64 environment. `uname -a` output:

```text
Before: HarmonyOS localhost HongMeng Kernel 1.13.0 #1 SMP Wed Nov  4 10:44:02 UTC 2026 aarch64 GNU/Linux
After: Linux localhost 6.6.89 #1 SMP Wed Nov  4 10:44:02 UTC 2026 aarch64 GNU/Linux
```

The following Linux-compatible kernels already return `Linux` and do not require this library:

- [Asterinas](https://github.com/asterinas/asterinas) ([identifier implementation](https://github.com/asterinas/asterinas/blob/885e0f5c411725f30f47a10d76d7cdd18de769d9/kernel/core/src/net/uts_ns.rs#L134-L143))
- [DragonOS](https://github.com/DragonOS-Community/DragonOS) ([identifier implementation](https://github.com/DragonOS-Community/DragonOS/blob/83b45abe3c1c63b263373502032e5d806dde6e49/kernel/src/process/namespace/uts_namespace.rs#L129-L134))

## How It Works

The library calls the real libc `uname(3)` through `RTLD_NEXT`, then selectively overwrites fields using `uname_stub` in `uname.c`.

Only these fields are overwritten:

- `sysname`
- `release`

These fields retain the values returned by the kernel:

- `nodename`
- `version`
- `machine`
- `domainname`

To spoof the hostname or machine identifier, set the corresponding fields in the source code.

If the real call fails, its return value and `errno` are preserved.

## Limitations

- Statically linked programs and programs that invoke the `SYS_uname` syscall directly cannot be interposed by this library.
- Secure execution scenarios such as set-user-ID and set-group-ID generally ignore or restrict `LD_PRELOAD`.
- The library only changes the structure returned by `uname`. It does not change procfs interfaces such as `/proc/version` or `/proc/sys/kernel/ostype`, nor does it intercept `gethostname` or `getdomainname`.
- HarmonyOS does not allow the system-provided `/usr/bin/uname` to be interposed through `LD_PRELOAD`; a third-party `uname` is required. For example, install coreutils with [Harmonybrew](https://atomgit.com/Harmonybrew): `brew install coreutils`.

## License

This project is licensed under the [0BSD](LICENSE) License.
