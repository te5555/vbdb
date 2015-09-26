#include <string.h>

static char *strchr_pointer; // just a pointer to find chars in the command string like X, Y, Z, E, etc

void process_commands()
{
  char *starpos = NULL;
#ifdef SDSUPPORT
	starpos = (strchr(strchr_pointer + 4,'*'));
	if(starpos!=NULL)
		*(starpos-1)='\0'; //ERROR
#endif
}

int main(int argc, char** argv)
{
	process_commands();
	return 0;
}

