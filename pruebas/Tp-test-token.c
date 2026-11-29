#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#define URL_PRUEBA "https://api.telegram.org/bot%s/getUpdates"
struct memory {
  char *response;
  size_t size;
};

static size_t cb(char *data, size_t size, size_t nmemb, void *clientp)
{
  size_t realsize = size * nmemb;
  struct memory *mem = clientp;

  char *ptr = realloc(mem->response, mem->size + realsize + 1);
  if(!ptr)
    return 0;  /* out of memory */

  mem->response = ptr;
  memcpy(&(mem->response[mem->size]), data, realsize);
  mem->size += realsize;
  mem->response[mem->size] = 0;

  return realsize;
}

static char *get_http (const char *url){
  CURLcode res;
  CURL *curl = curl_easy_init();
  struct memory chunk = {0};
  char *out = NULL;

  if (curl) {
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);
    res = curl_easy_perform(curl);
    if (res != 0){
      printf("Error Código: %d\n", res);
      free(chunk.response);
    } else {
      out = chunk.response;
    }
    curl_easy_cleanup(curl);
  }
  return out; 
}

static char *leer_token(const char *dir){
  
  FILE *f = fopen (dir, "r");
  
  if (f==NULL)
    return NULL;
  
    char buf[512];
  
  fgets(buf, 512, f);
  
  fclose(f);
  
  int len = strlen(buf);
  
  while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
    buf[len - 1] = '\0';
    len--;
  }
  
  char *token = malloc(len + 1);
  
  if (token == NULL)
    return NULL;
  
  strcpy(token, buf);
  return token;
} 
/*funciones:
    ...
    mensaje.
*/

int main(int argc, char *argv[])
{
  if (argc < 2){
    printf ("Debe ser una sola linea el Token");
    return 1;
  }
  char *token = leer_token(argv[1]);
  if (token == NULL){
    printf ("no se pudo leer");
    return 1;
  }
  char url[512];
  snprintf(url, sizeof(url), URL_PRUEBA, token);
  printf("Token: [%s]\n", token);
  printf("URL:   %s\n", url);
  char *json = get_http(url);
  if (json != NULL) {
    printf("%s\n", json);
    free(json);
  }
  free(token);
  return 0;
}