#include <stdlib.h>

long rmm_addr = 99999999999999999;

void apr_rmm_addr_get(char *ptr)
{
  *ptr = '\0';
}

void util_ald_alloc()
{
#if APR_HAS_SHARED_MEMORY
  /* allocate from shared memory */
  apr_rmm_addr_get((char*)calloc(rmm_addr, sizeof(char)));
#else
  // do something
#endif
}

void util_ald_create_cache()
{
  util_ald_alloc();
}

void util_ald_create_caches()
{
  util_ald_create_cache();
}

int main(void)
{
  util_ald_create_caches();
  return 0;
}
