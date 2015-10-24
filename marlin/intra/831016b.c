#include<stdbool.h>

int main(int argc, char **argv)
{
#ifndef ULTRALCD_H
#define ULTRALCD_H

#ifdef ULTRA_LCD
 //void lcd_setstatus(const char* message, const bool persist) {};
 // more functions
#else
 //void lcd_setstatus(const char* message) {};
 // more functions
#endif
#endif

#ifdef SDSUPPORT
	char time[30] = "time_here";
//    lcd_setstatus(time, true); // Error
#endif
  return 0;
}
