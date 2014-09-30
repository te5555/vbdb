
#if defined(CONFIG_ACPI) && defined(CONFIG_STUB_POULSBO)
#define CONFIG_ACPI_VIDEO
#endif


int main(int argc, char** argv)
{
#if defined(CONFIG_ACPI) && defined(CONFIG_STUB_POULSBO)
//  acpi_video_bus_put_one_device();
  #ifdef CONFIG_ACPI_VIDEO
  #ifdef CONFIG_BACKLIGHT_CLASS_DEVICE
  return;
  #endif
  return 0;
  #endif
#endif
}

