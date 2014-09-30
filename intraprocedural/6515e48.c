
int main(int argc, char** argv)
{
#ifdef CONFIG_MACH_OMAP_H4
//  omap_h4_map_io();
  #if defined(CONFIG_ARCH_OMAP2420)
    return;
  #endif
#endif
}
