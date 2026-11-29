#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#define API_URL "https://api.telegram.org/bot"
#define REG "Registro.txt"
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

char *codificar_espacios(const char *s){
  int n = strlen(s);
  char *out = malloc (n*3 + 1);
  if (out == NULL) 
    return NULL;
  int j = 0;
  for (int i = 0; i < n; i++){
   if (s[i] == ' ') {
      out[j] = '%';
      out[j + 1] = '2';
      out[j + 2] = '0';
      j += 3;
    } else {
      out[j] = s[i];
      j++;
    }
  }
  out[j] = '\0';
  return out;
}

void enviar(const char *token, const char *texto, long int chat_id){
  char *cod_esp = codificar_espacios (texto);

  if (cod_esp == NULL)
    exit (1);

  char url[1024];

snprintf(url, sizeof(url),
    "%s%s/sendMessage?chat_id=%ld&text=%s",
    API_URL, token, chat_id, cod_esp);

  char *respuesta = get_http(url);

  if (respuesta != NULL)
    free (respuesta);

  free (cod_esp);
}
void registrar(long int hora, const char *nombre, const char *mensaje){
  FILE *f = fopen (REG, "a");
  if (f == NULL)
    exit(1);
  fprintf(f, "%ld   %s:    %s\n", hora, nombre, mensaje);
  fclose (f);
}

int main(void)
{
  long int fecha = extraer_entero(json_prueba, "\"date\":");
  char *chat = strstr(json_prueba, "\"chat\":");
  char *nombre = (chat != NULL) ? extraer_cadena(chat, "\"first_name\":") : NULL;
  char *mensaje = extraer_cadena(json_prueba, "\"text\":");

  if (nombre != NULL && mensaje != NULL) {
    registrar(fecha, nombre, mensaje);
    registrar(fecha + 2, "bot", "Hola prueba!");
    printf("Guardado en %s\n", REG);
  }

  free(nombre);
  free(mensaje);
  return 0;
}