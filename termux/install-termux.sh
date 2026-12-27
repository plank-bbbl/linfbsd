#!/data/data/com.termux/files/usr/bin/bash
# LinFBSD for Termux
set -e
pkg install -y clang git 2>/dev/null || pkg install -y clang
cd "$(dirname "$0")/.."
cc -O2 -o linfbsd src/main.c
install -m755 linfbsd "$PREFIX/bin/linfbsd" 2>/dev/null || cp linfbsd "$PREFIX/bin/"
echo "Installed. Run: linfbsd"
linfbsd
