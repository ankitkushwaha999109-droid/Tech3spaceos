#ifndef SINUX_SYSCALLS_H
#define SINUX_SYSCALLS_H

#include <stdint.h>
#include <stddef.h>

enum sinux_syscall_number {
    SINUX_SYS_READ  = 0,
    SINUX_SYS_WRITE = 1,
    SINUX_SYS_OPEN  = 2,
    SINUX_SYS_CLOSE = 3,
    SINUX_SYS_BRK   = 12,
    SINUX_SYS_GETPID = 39,
    SINUX_SYS_NANOSLEEP = 162
};

static inline long sinux_syscall0(long number)
{
    long result;

    __asm__ volatile (
        "syscall"
        : "=a"(result)
        : "a"(number)
        : "rcx", "r11", "memory"
    );

    return result;
}

static inline long sinux_syscall1(
    long number, long arg1)
{
    long result;

    __asm__ volatile (
        "syscall"
        : "=a"(result)
        : "a"(number), "D"(arg1)
        : "rcx", "r11", "memory"
    );

    return result;
}

static inline long sinux_syscall3(
    long number, long arg1, long arg2, long arg3)
{
    long result;

    __asm__ volatile (
        "syscall"
        : "=a"(result)
        : "a"(number),
          "D"(arg1),
          "S"(arg2),
          "d"(arg3)
        : "rcx", "r11", "memory"
    );

    return result;
}

#endif


