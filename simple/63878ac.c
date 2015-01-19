
#include <assert.h>
#include <stdlib.h>

#ifdef CONFIG_ARCH_OMAP3

static int* _omap3_sram_configure_core_dpll;

int omap3_configure_core_dpll()
{
	assert(_omap3_sram_configure_core_dpll); // (6) ERROR
	return *_omap3_sram_configure_core_dpll;
}

#ifdef CONFIG_PM // DISABLED
static int some_int = 1;

void omap3_sram_restore_context(void)
{
	_omap3_sram_configure_core_dpll = &some_int;
}
#endif /* CONFIG_PM */

int omap3_core_dpll_m2_set_rate()
{
	omap3_configure_core_dpll(); // (5)
	return 0;
}

static int _omap2_init_reprogram_sdrc(void)
{
	int v;

	v = omap3_core_dpll_m2_set_rate(); // (4)

	return v;
}
#endif /* CONFIG_ARCH_OMAP3 */

static inline int omap34xx_sram_init(void)
{
#if defined(CONFIG_ARCH_OMAP3) && defined(CONFIG_PM) // DISABLED
	omap3_sram_restore_context();
#endif
	return 0;
}

int omap_sram_init(void)
{
	if (rand() % 2)
		omap34xx_sram_init();

	return 0;
}

void omap_sdrc_init()
{
	omap_sram_init(); // does nothing in ARCH_OPAM3 && !PM

	if (rand() % 2) { // evaluates to true
#ifdef CONFIG_ARCH_OMAP3
		_omap2_init_reprogram_sdrc(); // (3)
#endif
	}
}

static void omap3pandora_init(void)
{
	omap_sdrc_init(); // (2)
}

int main(int argc, char** argv)
{
	omap3pandora_init(); // (1)
	return 0;
}

