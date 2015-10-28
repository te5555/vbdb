#include <stdlib.h>
#include <string.h>

char *rmm_addr;

void util_ald_alloc()
{
#if APR_HAS_SHARED_MEMORY
  /* allocate from shared memory */
  strcat(rmm_addr, "something");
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
