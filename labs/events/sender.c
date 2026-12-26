// Several signals, one handler: which signal arrived, and who sent it.
#include <signal.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:sender]
static volatile sig_atomic_t number, sender;

// macOS forgets the sender of a signal that had to wait: here none is ever blocked.
static void on_signal(int sig, siginfo_t *info, void *context) {
    (void)context;
    sender = info->si_pid;
    number = sig; // last: main reads the sender only after this
}

int main(void) {
    struct sigaction act;
    memset(&act, 0, sizeof act);
    act.sa_sigaction = on_signal;
    act.sa_flags = SA_SIGINFO;
    sigaction(SIGUSR1, &act, NULL); // the same handler for both
    sigaction(SIGUSR2, &act, NULL);

    const int signals[] = {SIGUSR1, SIGUSR2};
    for (int i = 0; i < 2; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            kill(getppid(), signals[i]); // what the command `kill -USR1 pid` does
            pause();                     // stay alive until the parent has read who we are
        }
        while (number != signals[i]) { // the handler raises the flag
            usleep(1000);
        }
        kill(pid, SIGKILL);
        waitpid(pid, NULL, 0);
        printf("%s from %s\n", number == SIGUSR1 ? "SIGUSR1" : "SIGUSR2",
               sender == pid ? "my child" : "somebody else");
        expect(number == signals[i] && sender == pid, "sender");
    }
}

// --8<-- [end:sender]
