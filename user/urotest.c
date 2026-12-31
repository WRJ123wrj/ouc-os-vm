#include "kernel/types.h"
#include "kernel/riscv.h"
#include "kernel/memlayout.h"
#include "kernel/usyscall.h"
#include "user/user.h"

// Intentionally fault only in the child. The parent verifies the exit status.
int
main(void)
{
  int parent = getpid();
  if(parent != ugetpid())
    exit(1);
  printf("parent: getpid=%d ugetpid=%d\n", parent, ugetpid());
  if(vmlookup(USYSCALL) < 0)
    exit(1);
  int pid = fork();
  if(pid < 0)
    exit(1);
  if(pid == 0){
    int mine = getpid();
    if(mine == parent || ugetpid() != mine || vmlookup(USYSCALL) < 0)
      exit(2);
    printf("child: getpid=%d ugetpid=%d; attempting store\n", mine, ugetpid());
    volatile struct usyscall *page = (volatile struct usyscall *)USYSCALL;
    page->pid = -1;
    printf("unexpected: store succeeded\n");
    exit(3);
  }
  int status = 0;
  if(wait(&status) != pid || status != -1 || ugetpid() != parent){
    printf("USYSCALL READ-ONLY TEST FAILED\n");
    exit(1);
  }
  printf("child status=%d, parent pid=%d unchanged\n", status, ugetpid());
  printf("USYSCALL READ-ONLY TEST PASSED\n");
  exit(0);
}
