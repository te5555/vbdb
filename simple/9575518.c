
#include <stdio.h>
#include <stdlib.h>

#ifdef ENABLE_FEATURE_HTTPD_GZIP
int content_gzip;
#endif

void send_headers()
{
  if (content_gzip)
    printf("Content-Encoding: gzip\r\n");
}

void send_headers_and_exit()
{
  send_headers();
}

void handle_incoming_and_exit()
{
#ifdef ENABLE_FEATURE_HTTPD_GZIP
  if (rand() % 2)
    content_gzip = 1;
#endif
  
#ifdef ENABLE_FEATURE_HTTPD_BASIC_AUTH
  send_headers_and_exit();
#endif
}

void mini_httpd()
{
  handle_incoming_and_exit();
}

int main(int argc, char** argv)
{
  mini_httpd();
  return 0;
}