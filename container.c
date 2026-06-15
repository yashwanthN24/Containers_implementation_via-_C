#define _GNU_SOURCE

#include <sched.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#define STACK_SIZE (1024 * 1024)

static char stack[STACK_SIZE];

int container_main(void *arg)
{
    printf("=== Inside Container ===\n");

    /* Container hostname */
    if (sethostname("mycontainer", 11) != 0) {
        perror("sethostname");
        exit(1);
    }

    /* Change root filesystem */
    if (chroot("./rootfs") != 0) {
        perror("chroot");
        exit(1);
    }

    if (chdir("/") != 0) {
        perror("chdir");
        exit(1);
    }

    /* Create proc directory if missing */
    mkdir("/proc", 0555);

    /* Mount proc filesystem */
    if (mount("proc", "/proc", "proc", 0, NULL) != 0) {
        perror("mount proc");
    }

    printf("Container started successfully\n");
    printf("Hostname: mycontainer\n");
    printf("PID: %d\n", getpid());

    /* Launch Alpine shell */
    execl("/bin/sh", "sh", NULL);

    perror("execl");
    return 1;
}

int main()
{
    int flags =
        CLONE_NEWUTS |   // hostname namespace
        CLONE_NEWPID |   // PID namespace
        CLONE_NEWNS  |   // mount namespace
        CLONE_NEWNET |   // network namespace
        SIGCHLD;

    pid_t pid = clone(
        container_main,
        stack + STACK_SIZE,
        flags,
        NULL
    );

    if (pid == -1) {
        perror("clone");
        exit(EXIT_FAILURE);
    }

    waitpid(pid, NULL, 0);

    return 0;
}