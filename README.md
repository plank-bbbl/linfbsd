# LinFBSD

**FreeBSD 内核跑 Linux 发行版** —— 内置发行版，Termux 也能跑。

![license](https://img.shields.io/badge/license-MIT-blue)
![platform](https://img.shields.io/badge/platform-Linux%20%7C%20Windows%20%7C%20Termux-green)

## 这是什么

LinFBSD 探索一个反过来的思路：宿主是 **FreeBSD 内核**，上面跑的是
**Linux 发行版**的用户空间。FreeBSD 本身就有官方的 Linux 兼容层
**Linuxulator**（`linux.ko` / `linux64.ko`），能在 FreeBSD 上直接运行
未修改的 Linux 二进制。本项目把这个原理做成一个可运行的骨架演示，
并内置一个最小发行版 rootfs，开箱就能用。

> ⚠️ 诚实标注：这是**兼容层骨架演示**，不是完整的 FreeBSD 内核，
> 目前还不能执行未修改的 Linux ELF 二进制。真实 Linux ELF 加载与
> 完整 syscall 覆盖是下一里程碑。

## 原理

```
┌─────────────────────────────────────────┐
│  Linux 发行版用户空间 (内置 rootfs)       │
│  /bin/sh  /bin/ls  /bin/cat  /etc/...   │
├─────────────────────────────────────────┤
│  syscall 翻译层 (Linuxulator 概念)        │
│  Linux syscall 号 → 宿主操作             │
│  read=0 write=1 open=2 uname=63 ...     │
├─────────────────────────────────────────┤
│  FreeBSD 内核 (宿主概念层)                │
└─────────────────────────────────────────┘
```

- **syscall 翻译**：Linux 程序发出的系统调用（按 Linux 编号）被翻译层
  拦截，映射到宿主等价操作，未实现的返回 `-ENOSYS`。
- **内置发行版**：rootfs 编译进二进制，含 `/etc/os-release`、
  `/etc/motd` 和 busybox 风格内置命令，无需外部文件。
- **Termux 版**：手机上 `termux/install-termux.sh` 一键编译安装。

## 快速开始

### Linux / macOS
```bash
cc -O2 -o linfbsd src/main.c
./linfbsd            # 启动自测
./linfbsd uname -a
./linfbsd ls /bin
./linfbsd cat /etc/os-release
./linfbsd sh         # 交互终端 (bash 同样)
```

### Termux (Android)
```bash
bash termux/install-termux.sh
linfbsd sh           # 交互终端
```

或从 Releases 下载 `linfbsd-arm64`（musl 静态）：`chmod +x linfbsd-arm64 && ./linfbsd-arm64 sh`

### Windows
从 [Releases](../../releases) 下载 `linfbsd.exe` 直接运行。

## 内置命令

`ls` `cat` `echo` `uname` `whoami` `pwd` `date` `help` `exit`

## 构建

GitHub Actions 自动构建 Linux + Windows 双平台产物，打 `v*` tag
自动发 Release 附产物。

## 路线图

- [x] syscall 翻译层骨架 + 内置 rootfs 发行版
- [x] Termux 版
- [ ] ELF64 PT_LOAD 真执行
- [ ] 更多 syscall（fork/execve/mmap/socket）
- [ ] 外置 rootfs 目录挂载

## License

MIT © 2026 鈴木
