
int main(int argc, char** argv)
{
#ifdef CONFIG_BCM47XX
// bcm47xx_gpio_get_value();
  #ifdef CONFIG_SSB_DRIVER_EXTIF
  return 0;
  #endif
#endif
  return 0;
}