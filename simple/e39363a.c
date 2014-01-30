
#ifdef CONFIG_NETPOLL
int netpoll_setup()
{
  int err;

#ifdef CONFIG_IPV6
  err = -1;
#else
  goto put;
#endif

put:
  return err; // ERROR
}
#endif

int main()
{
#ifdef CONFIG_NETPOLL
  netpoll_setup();
#endif
  return 0;
}

