#ifndef COMMON_IRIXCRASH_H
#define COMMON_IRIXCRASH_H

/*
** IRIX: print the faulting PC and a stack trace (libexc) on SIGSEGV, SIGBUS,
** SIGILL and SIGFPE, then die with the signal as before. The trace is of the
** thread that faulted, which also covers crashes in library threads (OpenAL's
** mixer) where dbx and core files are of little help.
*/
#ifdef __sgi
#include <libexc.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <ucontext.h>
#include <unistd.h>

static void Irix_Crash_Handler(int sig, siginfo_t* info, void* context)
{
    ucontext_t* uc = (ucontext_t*)context;
    fprintf(stderr,
            "\n*** signal %d (code %d) at pc 0x%llx, address 0x%lx\n",
            sig,
            info ? info->si_code : 0,
            uc ? (unsigned long long)uc->uc_mcontext.gregs[CTX_EPC] : 0ULL,
            info ? (unsigned long)info->si_addr : 0UL);
    // The registers: optimised builds have no usable stack trace, but $ra
    // names the caller and the argument/temporary registers the bad values.
    if (uc) {
        for (int r = 0; r < 32; r++) {
            fprintf(stderr,
                    "r%-2d %08llx%s",
                    r,
                    (unsigned long long)uc->uc_mcontext.gregs[r],
                    (r % 8) == 7 ? "\n" : " ");
        }
    }
    trace_back_stack_and_print();
    fflush(stderr);
    signal(sig, SIG_DFL);
    raise(sig);
}

static void Install_Crash_Handler(void)
{
    static const int signals[] = {SIGSEGV, SIGBUS, SIGILL, SIGFPE};
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = Irix_Crash_Handler;
    sa.sa_flags = SA_SIGINFO;
    sigemptyset(&sa.sa_mask);
    for (unsigned i = 0; i < sizeof(signals) / sizeof(signals[0]); i++) {
        sigaction(signals[i], &sa, NULL);
    }
}
#else
static inline void Install_Crash_Handler(void)
{
}
#endif

#endif
