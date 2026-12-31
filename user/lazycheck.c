#include "kernel/types.h"
#include "kernel/riscv.h"
#include "kernel/memlayout.h"
#include "user/user.h"

static void
check(int ok, const char *what)
{
  if(!ok){
    fprintf(2, "FAIL: %s\n", what);
    exit(1);
  }
}

// A normal return from the store is an error, even if exit(2) is nonzero.
static void
expect_fault(const char *name, uint64 va)
{
  int pid = fork();
  check(pid >= 0, "fork");
  if(pid == 0){
    *(volatile char *)va = 99;
    exit(2);
  }
  int status = 0;
  check(wait(&status) == pid && status == -1, name);
  printf("PASS: %s (child status %d)\n", name, status);
}

int
main(void)
{
  char *p = sbrklazy(3 * PGSIZE);
  check(p != SBRK_ERROR && ((uint64)p % PGSIZE) == 0, "reserve");
  volatile char *v = p;
  printf("Before first load:\n");
  vmlookup((uint64)p);
  for(int i = 0; i < PGSIZE; i++)
    check(v[i] == 0, "new page must be zero");
  v[37] = 42;
  check(v[37] == 42, "read then write");
  printf("After first load and store:\n");
  vmlookup((uint64)p);
  printf("Untouched neighbor:\n");
  vmlookup((uint64)p + PGSIZE);
  printf("PASS: zero-filled page and read/write\n");

  int fd[2];
  char byte = 1;
  check(pipe(fd) == 0, "pipe");
  check(write(fd[1], p + PGSIZE + 9, 1) == 1, "copyin");
  check(read(fd[0], &byte, 1) == 1 && byte == 0, "copyin zero");
  check(write(fd[1], "Z", 1) == 1, "pipe data");
  check(read(fd[0], p + 2*PGSIZE + 7, 1) == 1, "copyout");
  check(v[2*PGSIZE + 7] == 'Z', "copyout data");
  close(fd[0]);
  close(fd[1]);
  printf("PASS: copyin and copyout on untouched pages\n");

  char *q = sbrklazy(PGSIZE);
  check(q != SBRK_ERROR, "reserve one page");
  expect_fault("one past end", (uint64)q + PGSIZE);
  expect_fault("stack guard", (uint64)p - 2*PGSIZE);
  expect_fault("read-only PID page", USYSCALL);
  check(ugetpid() == getpid(), "PID unchanged");
  check(sbrklazy(-PGSIZE) != SBRK_ERROR, "release hole");
  check(sbrklazy(1) == q, "reserve one byte");
  expect_fault("past unaligned break", (uint64)q + 1);
  check(*(volatile char *)q == 0, "last valid byte");
  printf("ALL LAZYCHECK TESTS PASSED\n");
  exit(0);
}
