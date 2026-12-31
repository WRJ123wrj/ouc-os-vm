#include "kernel/types.h"
#include "user/user.h"

// Accept hexadecimal with or without a prefix. Reject partial parses.
static int
parse_hex(const char *s, uint64 *out)
{
  if(s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
    s += 2;
  if(!*s)
    return -1;
  uint64 value = 0;
  while(*s){
    char c = *s++;
    int digit;
    if(c >= '0' && c <= '9')
      digit = c - '0';
    else if(c >= 'a' && c <= 'f')
      digit = c - 'a' + 10;
    else if(c >= 'A' && c <= 'F')
      digit = c - 'A' + 10;
    else
      return -1;
    if(value > (~(uint64)0 >> 4))
      return -1;
    value = (value << 4) | digit;
  }
  *out = value;
  return 0;
}

int
main(int argc, char **argv)
{
  uint64 va;
  if(argc != 2){
    fprintf(2, "usage: uvmlookup <virtual_address>\n");
    exit(1);
  }
  if(parse_hex(argv[1], &va) < 0){
    fprintf(2, "invalid hex address: %s\n", argv[1]);
    exit(1);
  }
  printf("=== OUC uvmlookup ===\n");
  printf("query VA    : %s\n", argv[1]);
  exit(vmlookup(va) < 0);
}
