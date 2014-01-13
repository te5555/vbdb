
#ifdef CONFIG_TWL4030_CORE
#define CONFIG_IRQ_DOMAIN
#endif

#ifdef CONFIG_IRQ_DOMAIN
struct irq_domain_ops {
  int __foo;
};

static struct irq_domain_ops irq_domain_simple_ops;

struct irq_domain {
  const struct irq_domain_ops *ops;
};

void irq_domain_add(struct irq_domain *domain)
{
  int irq = domain->ops->__foo; // ERROR
}
#endif

#ifdef CONFIG_TWL4030_CORE
static int
twl_probe()
{
  static struct irq_domain domain;

#ifdef CONFIG_OF_IRQ
  domain.ops = &irq_domain_simple_ops;
#endif

  irq_domain_add(&domain);
}
#endif

int main(int argc, char** argv)
{
#ifdef CONFIG_TWL4030_CORE
  twl_probe();
#endif
  return 0;
}

