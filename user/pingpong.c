#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define WRITE 1
#define READ 0

int main(int argc, char** argv) {
    int p1[2];
    int p2[2];
    pipe(p1);
    pipe(p2);

    if (fork() == 0) {
      char* cbuf = "b";
      while (read(p1[READ], cbuf, 1) == 0) {
        sleep(1);
      }
      printf("%d: received ping\n", getpid());
      write(p2[WRITE], cbuf, 1);
    } else {
      char* pbuf = "a";
      write(p1[WRITE], pbuf, 1);
      while (read(p2[READ], pbuf, 1) == 0) {
        sleep(1);
      }
      printf("%d: received pong\n", getpid());
    }
    exit(0);
}
