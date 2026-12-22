#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"


char* SEARCH= "";

char*
fmtname(char *path)
{
  char *p;

  for(p=path+strlen(path); p >= path && *p != '/'; p--)
    ;
  p++;
  return p;
}

void
find(char *path)
{
  char buf[512], *p;
  int fd;
  struct dirent de;
  struct stat st;

  if((fd = open(path, 0)) < 0){
    fprintf(2, "ls: cannot open %s\n", path);
    return;
  }

  if(fstat(fd, &st) < 0){
    fprintf(2, "ls: cannot stat %s\n", path);
    close(fd);
    return;
  }

  switch(st.type){
  case T_FILE:
    if (strcmp(SEARCH, "")==0||(strcmp(fmtname(path), SEARCH)==0)) 
        printf("%s\n", path);
    break;

  case T_DIR:
    if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
      printf("ls: path too long\n");
      break;
    }
    strcpy(buf, path);
    p = buf+strlen(buf);
    *p++ = '/';
    while(read(fd, &de, sizeof(de)) == sizeof(de)){
      if(de.inum == 0 || strcmp(de.name, ".")*strcmp(de.name, "..")==0)
        continue;
      memmove(p, de.name, sizeof(de));
      p[DIRSIZ] = 0;
      if(stat(buf, &st) < 0){
        printf("ls: cannot stat %s\n", buf);
        continue;
      }
      find(buf);
    }
    break;
  }
  close(fd);
  return;
}

int
main(int argc, char *argv[])
{
  switch (argc){
      case 1:
        find(".");
        break;
      case 2:
        find(argv[1]);
        break;
      case 3:
        SEARCH = argv[2];
        find(argv[1]);
        break;
      default:
        printf("Usage: find <path> <search term>");
        exit(1);
  }
  exit(0);
}
