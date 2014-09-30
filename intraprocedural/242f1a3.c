
int main(int argc, char** argv)
{
#ifdef CONFIG_CRYPTO_TEST
//  test_cipher();
  #ifdef CONFIG_CRYPTO_BLKCIPHER
  return 0;
  #endif
#endif
}

