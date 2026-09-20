/*
 * ts_syscall.c
 *
 *  Created on: 2026/05/05
 *      Author: yoshi
 */

/*
 * ts_syscalls.c
 * Minimal newlib syscall stubs for T-Sketch.
 * Route stdout/stderr write() to SEGGER RTT.
 */

#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>
#include <stdint.h>

#include "../SEGGER_RTT/SEGGER_RTT.h"

int _write(int fd, const char *buf, int len)
{
    (void)fd;

    if (buf == NULL || len <= 0) {
        return 0;
    }

    SEGGER_RTT_Write(0, buf, (unsigned)len);
    return len;
}

int _read(int fd, char *buf, int len)
{
    (void)fd;
    (void)buf;
    (void)len;

    errno = ENOSYS;
    return -1;
}

int _close(int fd)
{
    (void)fd;

    errno = ENOSYS;
    return -1;
}

int _lseek(int fd, int ptr, int dir)
{
    (void)fd;
    (void)ptr;
    (void)dir;

    errno = ENOSYS;
    return -1;
}

int _fstat(int fd, struct stat *st)
{
    (void)fd;

    if (st != NULL) {
        st->st_mode = S_IFCHR;
    }

    return 0;
}

int _isatty(int fd)
{
    (void)fd;
    return 1;
}

int _kill(int pid, int sig)
{
    (void)pid;
    (void)sig;

    errno = EINVAL;
    return -1;
}

int _getpid(void)
{
    return 1;
}


