#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
const char json_prueba[] = "{\"ok\":true,\"result\":[{\"update_id\":123456789,\"message\":{\"message_id\":12,\"from\":{\"id\":1020304050,\"is_bot\":false,\"first_name\":\"JuanPepe\",\"last_name\":\"Perez\",\"username\":\"JuanPepe123\",\"language_code\":\"es\"},\"chat\":{\"id\":1020304050,\"first_name\":\"JuanPepe\",\"last_name\":\"Perez\",\"username\":\"JuanPepe123\",\"type\":\"private\"},\"date\":1700000000,\"text\":\"AbCdEf\"}}]}";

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

long int extraer_entero (const char *json, const char *clave) {
    char *p = strstr (json, clave);
  if (p==NULL)
    return -1;
  p = p + strlen (clave);
  while (*p==' ')
  p++;
return atol(p);
}

char *extraer_cadena (const char *json, const char *clave){
  char *p = strstr (json, clave);
  if (p==NULL)
    return NULL;
  p = p + strlen (clave);
  while (*p != '\0' && *p != '"')
    p++;
  p++;
  int len = 0;
  while (p[len] != '\0' && p[len] != '"')
    len ++;
  char *out = malloc (len + 1);
  if (out == NULL)
    return NULL;
  strncpy (out, p, len);
  out[len] = '\0';
  return out;
}

int main(int argc, char *argv[])
{

    long int update_id = extraer_entero(json_prueba, "\"update_id\":");
    long int fecha = extraer_entero(json_prueba, "\"date\":");
    char *nombre = extraer_cadena (json_prueba, "\"first_name\":");
    char *msj = extraer_cadena (json_prueba, "\"text\":");
    char *chat = strstr(json_prueba, "\"chat\":");
    long int chat_id = (chat != NULL) ? extraer_entero(chat, "\"id\":") : -1;

    printf("update_id: %ld\n", update_id);
    printf("chat_id:   %ld\n", chat_id);
    printf("date:      %ld\n", fecha);
    printf("first_name:      %s\n", nombre);
    printf("texto:      %s\n", msj);

  free(nombre);
  free(msj);
    return 0;
  
}
