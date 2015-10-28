#include <stdio.h>

#ifndef APR_NETWORK_IO_H
#if APR_HAVE_IPV6
#define APR_INET6 6
#endif
#endif

int parse_url()
{
  int family = APR_INET6;
}

int main(void)
{
  parse_url();
  return 0;
}
