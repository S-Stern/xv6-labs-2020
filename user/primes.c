#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void filter(int left) {
    int p = 0;
    if (read(left, &p, sizeof(int)) <= 0) {
        return;
    }

    printf("prime %d\n", p);

    int r[2];
    pipe(r);
    if (fork() == 0) {
        close(r[1]);
        filter(r[0]);
        exit(0);
    }

    int n = 0;
    while (read(left, &n, sizeof(int)) > 0) {
        if (n % p > 0) {
            write(r[1], &n, sizeof(int));
        }
    }
    close(r[1]);
    return;
}

int main(int argc, char** argv) {
    int r[2];
    pipe(r);

    if (fork() == 0) {
        close(r[1]);
        filter(r[0]);
        exit(0);
    }

    for (int i=2; i<=35; i++) {
        write(r[1], &i, sizeof(int));
    }

    close(r[1]);

    while(wait(0) != -1){}

    exit(0);
}
