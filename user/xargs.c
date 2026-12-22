#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "user/user.h"
#include "kernel/fs.h"


int main(int argc, char **argv) {
    char *sub_argv[argc + 1];
    char buf[512];
    buf[511] = 0;
    for (int i=1;i<=argc;i++){
        sub_argv[i-1]=argv[i];
    }
    sub_argv[argc - 1] = buf;

    char *p=buf;
    while (read(0, p, 1) == 1) {
        if (*p != '\n') {
            p++;
            continue;
        }

        *p = 0;
        if (fork() == 0) {
            exec(sub_argv[0], sub_argv);
        } 
        wait(0);
        p=buf;
    }
    exit(0);
}
