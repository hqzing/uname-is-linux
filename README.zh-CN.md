<div align="center">
<p><a href="README.md">English</a> | 简体中文</p>
</div>

# uname-is-linux

`uname-is-linux` 是一个面向 Linux 兼容内核的 `LD_PRELOAD` 共享库，让 `uname` 将内核名称显示为 `Linux`，帮助解决程序因内核标识差异而无法正常工作的问题。

## 构建

使用 GCC 构建：

```sh
gcc -fPIC -shared uname.c -o libuname.so
```

或使用 Clang 构建：

```sh
clang -fPIC -shared uname.c -o libuname.so
```

## 使用

将 `libuname.so` 的完整路径加入 `LD_PRELOAD` 环境变量，使本库对之后启动的程序生效：

```sh
export LD_PRELOAD="$HOME/uname-is-linux/libuname.so${LD_PRELOAD:+:$LD_PRELOAD}"

# 输出：Linux
uname
```

## 支持的内核

### [Maestro](https://github.com/maestro-os/maestro)

已在 QEMU x86_64 环境验证，`uname -a` 的结果：

```text
加载前：maestro 0.1.0 x86_64 Linux
加载后：Linux 6.6.89 x86_64 Linux
```

### HongMeng

已在 HarmonyOS aarch64 环境验证，`uname -a` 的结果：

```text
加载前：HarmonyOS localhost HongMeng Kernel 1.13.0 #1 SMP Wed Nov  4 10:44:02 UTC 2026 aarch64 GNU/Linux
加载后：Linux localhost 6.6.89 #1 SMP Wed Nov  4 10:44:02 UTC 2026 aarch64 GNU/Linux
```

以下 Linux 兼容内核已直接返回 `Linux`，无需使用本库：

- [Asterinas](https://github.com/asterinas/asterinas)（[标识符实现源码](https://github.com/asterinas/asterinas/blob/885e0f5c411725f30f47a10d76d7cdd18de769d9/kernel/core/src/net/uts_ns.rs#L134-L143)）
- [DragonOS](https://github.com/DragonOS-Community/DragonOS)（[标识符实现源码](https://github.com/DragonOS-Community/DragonOS/blob/83b45abe3c1c63b263373502032e5d806dde6e49/kernel/src/process/namespace/uts_namespace.rs#L129-L134)）

## 原理

库通过 `RTLD_NEXT` 调用 libc 中真正的 `uname(3)`，再根据 `uname.c` 中的 `uname_stub` 选择性覆盖字段。

只覆盖：

- `sysname`
- `release`

以下字段保留真实结果：

- `nodename`
- `version`
- `machine`
- `domainname`

需要伪造主机名或机器标识时，也可以直接在源码中设置对应字段。

真实调用失败时，返回值和 `errno` 保持不变。

## 限制

- 静态链接程序以及直接执行 `SYS_uname` 系统调用的程序无法通过本库拦截。
- set-user-ID、set-group-ID 等安全执行场景通常会忽略或限制 `LD_PRELOAD`。
- 本库只修改 `uname` 返回结构，不修改 `/proc/version`、`/proc/sys/kernel/ostype` 等 procfs 接口，也不拦截 `gethostname` 或 `getdomainname`。
- HarmonyOS 不允许通过 `LD_PRELOAD` 拦截系统自带的 `/usr/bin/uname`，需要使用第三方 `uname`。例如，通过 [Harmonybrew](https://atomgit.com/Harmonybrew) 安装 coreutils：`brew install coreutils`。

## 许可证

本项目使用 [0BSD](LICENSE) 许可证。
