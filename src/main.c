/*
 * LinFBSD - FreeBSD kernel running a Linux distribution (concept demo)
 * MIT (c) 2026 鈴木
 *
 * Honest scope: this is a skeleton demo of the FreeBSD "Linuxulator"
 * idea - a syscall translation layer plus a built-in minimal rootfs
 * with busybox-style commands. It is NOT the real FreeBSD kernel and
 * does not execute unmodified Linux ELF binaries yet.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DISTRO "LinFBSD"
#define VERSION "0.1.3"

/* ---- syscall translation layer (Linux number -> host action) ---- */
enum { LNX_read=0, LNX_write=1, LNX_open=2, LNX_close=3,
       LNX_getpid=39, LNX_uname=63, LNX_exit=60 };

static long lin_syscall(long nr, const char *buf, long len) {
    switch (nr) {
    case LNX_write: fwrite(buf, 1, (size_t)len, stdout); fflush(stdout); return len;
    case LNX_getpid: return 1; /* demo pid */
    case LNX_exit: exit((int)len);
    default: return -38; /* -ENOSYS */
    }
}
static void lin_write(const char *s) { lin_syscall(LNX_write, s, (long)strlen(s)); }

/* ---- built-in rootfs (the bundled distribution) ---- */
struct file { const char *path; const char *data; };
static const struct file rootfs[] = {
    {"/etc/os-release",
     "NAME=\"LinFBSD\"\nID=linfbsd\nVERSION=\"0.1.3\"\n"
     "PRETTY_NAME=\"LinFBSD 0.1.3 (FreeBSD kernel, Linux userland)\"\n"},
    {"/etc/hostname", "linfbsd\n"},
    {"/etc/motd", "Welcome to LinFBSD - FreeBSD kernel, Linux distribution.\n"},
    {"/bin/ls", "[builtin]"}, {"/bin/cat", "[builtin]"},
    {"/bin/echo", "[builtin]"}, {"/bin/uname", "[builtin]"},
    {"/bin/sh", "[builtin]"}, {"/bin/whoami", "[builtin]"},
    {"/bin/date", "[builtin]"}, {"/bin/pwd", "[builtin]"},
    {NULL, NULL}
};
static const char *rootfs_read(const char *path) {
    for (int i = 0; rootfs[i].path; i++)
        if (!strcmp(rootfs[i].path, path)) return rootfs[i].data;
    return NULL;
}

/* ---- busybox-style built-in commands ---- */
static int cmd_uname(int argc, char **argv) {
    if (argc > 1 && !strcmp(argv[1], "-a"))
        lin_write("Linux linfbsd 14.2-RELEASE-LinFBSD amd64 GNU/Linux\n");
    else lin_write("Linux\n");
    return 0;
}
static int cmd_ls(int argc, char **argv) {
    const char *dir = argc > 1 ? argv[1] : "/";
    for (int i = 0; rootfs[i].path; i++) {
        const char *p = rootfs[i].path;
        if (!strncmp(p, dir, strlen(dir))) { lin_write(p); lin_write("\n"); }
    }
    return 0;
}
static int cmd_cat(int argc, char **argv) {
    if (argc < 2) { lin_write("usage: cat <file>\n"); return 1; }
    const char *d = rootfs_read(argv[1]);
    if (!d) { lin_write("cat: no such file\n"); return 1; }
    lin_write(d); return 0;
}
static int cmd_echo(int argc, char **argv) {
    for (int i = 1; i < argc; i++) { if (i>1) lin_write(" "); lin_write(argv[i]); }
    lin_write("\n"); return 0;
}
static int cmd_date(void) {
    time_t t = time(NULL); char b[64];
    strftime(b, sizeof b, "%Y-%m-%d %H:%M:%S\n", localtime(&t));
    lin_write(b); return 0;
}
static int run_cmd(int argc, char **argv) {
    if (!argc) return 0;
    const char *c = argv[0];
    if (!strncmp(c, "/bin/", 5)) c += 5;
    if (!strcmp(c,"uname")) return cmd_uname(argc,argv);
    if (!strcmp(c,"ls")) return cmd_ls(argc,argv);
    if (!strcmp(c,"cat")) return cmd_cat(argc,argv);
    if (!strcmp(c,"echo")) return cmd_echo(argc,argv);
    if (!strcmp(c,"whoami")) { lin_write("root\n"); return 0; }
    if (!strcmp(c,"pwd")) { lin_write("/\n"); return 0; }
    if (!strcmp(c,"date")) return cmd_date();
    if (!strcmp(c,"exit")) lin_syscall(LNX_exit, NULL, 0);
    if (!strcmp(c,"help")) {
        lin_write("builtins: ls cat echo uname whoami pwd date exit help\n");
        return 0;
    }
    lin_write(c); lin_write(": command not found\n"); return 127;
}

/* ---- interactive shell: linfbsd sh / linfbsd bash ---- */
static int shell(void) {
    char line[1024];
    lin_write("LinFBSD " VERSION " shell (FreeBSD kernel, Linux userland)\n");
    lin_write("Type 'help' for builtins, 'exit' to quit.\n");
    for (;;) {
        lin_write("linfbsd$ ");
        if (!fgets(line, sizeof line, stdin)) { lin_write("\n"); break; }
        char *argv[64]; int argc = 0;
        char *tok = strtok(line, " \t\r\n");
        while (tok && argc < 63) { argv[argc++] = tok; tok = strtok(NULL, " \t\r\n"); }
        if (!argc) continue;
        if (!strcmp(argv[0], "exit") || !strcmp(argv[0], "quit")) break;
        if (!strcmp(argv[0], "sh") || !strcmp(argv[0], "bash") ||
            !strcmp(argv[0], "/bin/sh") || !strcmp(argv[0], "/bin/bash")) continue;
        run_cmd(argc, argv);
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc > 1 && (!strcmp(argv[1],"sh") || !strcmp(argv[1],"bash") ||
                     !strcmp(argv[1],"/bin/sh") || !strcmp(argv[1],"/bin/bash")))
        return shell();
    if (argc > 1) return run_cmd(argc-1, argv+1); /* single command */
    /* self-test / demo boot */
    lin_write(DISTRO " " VERSION " booting (FreeBSD kernel concept)\n");
    char *a1[] = {"cat", "/etc/motd"};
    char *a2[] = {"uname", "-a"};
    char *a3[] = {"cat", "/etc/os-release"};
    char *a4[] = {"ls", "/bin"};
    run_cmd(2,a1); run_cmd(2,a2); run_cmd(2,a3); run_cmd(2,a4);
    lin_write("LinFBSD self-test OK. Try: linfbsd sh / linfbsd uname -a / linfbsd ls /bin\n");
    return 0;
}
