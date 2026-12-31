#include "kernel/types.h"
#include "kernel/riscv.h"
#include "user/user.h"

int global_var = 123;

int
main(void)
{
  int local_var = 456;

  printf("\n===OUC===c1: address analysis ===\n");
  uint64 va = (uint64)&local_var;
  printf("stack address : 0x%lx\n", va);
  for(int level = 2; level >= 0; level--)
    printf("VPN[%d]        : %d\n", level, (int)PX(level, va));
  printf("offset        : 0x%lx\n", va & (PGSIZE - 1));

  printf("\n===OUC===c1: address analysis Done ===\n");

  // calling vmprint() to print the current process's page table
  printf("\n===OUC===c1: vmprint() ===\n");
  if(vmprint() < 0){
    printf("vmprint failed\n");
    exit(1);
  }
  printf("\n===OUC===c1: vmprint() Done ===\n");



  exit(0);
}
