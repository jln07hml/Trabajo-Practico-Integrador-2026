/*
 * Trabajo Practico Integrador - Informatica I (2026)
 * Repositorio: https://github.com/jln07hml/Trabajo-Practico-Integrador-2026
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define API_URL "https://api.telegram.org/bot"
#define REG "Registro.txt"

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
  
  if (f == NULL)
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

int main(int argc, char *argv[]){ 
  if (argc != 2){
    printf ("Uso: %s <archivo_token>\n", argv[0]);
    return 1;
  }

  char *token = leer_token(argv[1]);

  if (token == NULL)
    return 1;

  long int offset = 0;

  char url[1024];

  while (1){

    if (offset > 0){
      snprintf (url, sizeof(url), "%s%s/getUpdates?offset=%ld", API_URL, token, offset);
    }else {
      snprintf (url, sizeof(url), "%s%s/getUpdates", API_URL, token);
    }

    char *json = get_http(url);

    if (json==NULL){
      free (json);
      sleep (2);
      continue;
    }
    
    if (strstr(json, "\"result\":[]") != NULL){
      free (json);
      sleep (2);
      continue;
    }
    long int update_id = extraer_entero (json, "\"update_id\":");
    if (update_id >= 0)
      offset = update_id + 1;

    long chat_id = extraer_entero(json, "\"chat\":{\"id\":");
    char *nombre = extraer_cadena(json, "\"first_name\":");
    char *texto = extraer_cadena(json, "\"text\":");
    long hora = extraer_entero(json, "\"date\":");

    if (texto != NULL) {
      registrar(hora, nombre, texto);
      char respuesta[4096];

      if (strstr(texto, "hola") != NULL || strstr(texto, "Hola") != NULL) {
        sprintf(respuesta, "Hola, %s", nombre);
        enviar(token, respuesta, chat_id);
        registrar(hora, "bot", respuesta);
    } else if (strstr(texto, "chau") != NULL || strstr(texto, "Chau") != NULL) {
        sprintf(respuesta, "Chau %s, hasta luego!", nombre);
        enviar(token, respuesta, chat_id);
        registrar(hora, "bot", respuesta);
    }
  }
  free(nombre);
  free(texto);
  free(json);
  sleep (2);
  }

}