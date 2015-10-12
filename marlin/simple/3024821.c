#include <stdio.h>

#if defined (THERMAL_RUNAWAY_PROTECTION_PERIOD) && THERMAL_RUNAWAY_PROTECTION_PERIOD > 0
void thermal_runaway_protection(int *state, unsigned long *timer, float temperature, float target_temperature, int heater_id, int period_seconds, int hysteresis_degc)
{
if (temperature >= (target_temperature - hysteresis_degc))
      {
        *timer = millis();
      } 
      else if ( (millis() - *timer) > (period_seconds) * 1000)
      {
        printf("%s","Thermal Runaway, system stopped! Heater_ID: ");
        printf("%d",(int)heater_id);
        printf("%s","THERMAL RUNAWAY");
      }
 }
#endif

void main(){
  thermal_runaway_protection(0, 123456789l, 156.4f, 120.4f, 1, 10, 1);
}