
#include <stdio.h>

#define SIGTERM     15	/* software termination signal from kill */
#define SIGUSR1     30	/* user defined signal 1 */
#define SIGUSR2     31	/* user defined signal 2 */

int main(int argc, char** argv)
{
//  run_actions();
  int sig = SIGUSR1;
#ifndef ENABLE_DEBUG_INIT
  char *m;

  if (sig == SIGTERM) {
    m = "reboot";
  } else if (sig == SIGUSR2) {
    m = "poweroff";
  } else {
    m = "halt";
  }
  printf("Requesting system %s.", m);
#endif
  return 0;
}