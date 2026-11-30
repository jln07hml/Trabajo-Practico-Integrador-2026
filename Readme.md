# Bot de Telegram en C — Trabajo Práctico Integrador (2026)

Implementación de un bot de Telegram desarrollado en lenguaje C (estándar C99) utilizando la biblioteca `libcurl` para la comunicación HTTP/HTTPS con la API oficial de Telegram.

- **Asignatura:** Informática I (2026)
- **Repositorio:** [https://github.com/jln07hml/Trabajo-Practico-Integrador-2026](https://github.com/jln07hml/Trabajo-Practico-Integrador-2026)

---

## Características principales

- **Lectura segura de credenciales:** Carga el token de la API desde un archivo externo pasado como argumento por línea de comandos (`argv[1]`), evitando exponer datos sensibles en el código fuente.
- **Polling continuo con control de `offset`:** Consulta periódicamente el endpoint `/getUpdates` cada 2 segundos (`sleep(2)`) y actualiza `offset = update_id + 1` para evitar procesar mensajes duplicados.
- **Parseo manual de JSON en C:** Extrae valores numéricos (`update_id`, `chat.id`, `date`) y cadenas de texto (`chat.first_name`, `text`) utilizando manejo de punteros y memoria dinámica (`malloc`, `realloc`, `free`).
- **Codificación de URL y respuestas automáticas:** Convierte los espacios en `%20` para enviar mensajes válidos mediante `/sendMessage`, respondiendo automáticamente a saludos (`hola` / `Hola`) y despedidas (`chau` / `Chau`) personalizados con el nombre del usuario.
- **Historial persistente (`Registro.txt`):** Registra en modo acumulativo (`"a"`) cada mensaje recibido y cada respuesta enviada por el bot junto con su marca de tiempo Unix.

---

## Requisitos previos

Para compilar y ejecutar el proyecto en un entorno Linux o WSL (Ubuntu/Debian), necesitás tener instalados:

- Compilador `gcc` (con soporte para C99)
- Herramienta `make`
- Biblioteca de desarrollo `libcurl`

Podés instalar las dependencias en sistemas basados en Debian/Ubuntu con:

```bash
sudo apt update
sudo apt install build-essential libcurl4-openssl-dev
```

---

## Estructura del proyecto

```text
Trabajo-Practico-Integrador-2026/
├── tpI_final.c      # Código fuente principal del bot
├── Makefile         # Automatización de compilación y ejecución
├── .gitignore       # Exclusión de binarios, logs y credenciales
├── pruebas/         # Pruebas unitarias/offline con datos ficticios (opcional)
├── token.txt        # (Local - no incluido en Git) Token del bot de Telegram
└── Registro.txt     # (Generado en ejecución - no incluido en Git) Historial de chat
```

---

## Configuración y Uso

### 1. Clonar el repositorio

```bash
git clone https://github.com/jln07hml/Trabajo-Practico-Integrador-2026.git
cd Trabajo-Practico-Integrador-2026
```

### 2. Configurar el token de Telegram

Creá un archivo llamado `token.txt` en la raíz del proyecto y pegá en su primera línea el token otorgado por **@BotFather** (sin espacios ni líneas adicionales):

```bash
echo "123456789:AAH_tu_token_aqui" > token.txt
```

> **Nota:** El archivo `token.txt` está listado en `.gitignore` para evitar que se suba por accidente al repositorio público.

### 3. Compilar

Usando el `Makefile` incluido (compila con las banderas estrictas `-std=c99 -pedantic-errors -Wall -Wextra -g` y enlaza `-lcurl`):

```bash
make
```

O de forma manual directamente con `gcc`:

```bash
gcc -std=c99 -pedantic-errors -Wall -Wextra -g tpI_final.c -o bot -lcurl
```

### 4. Ejecutar

Podés iniciar el bot mediante `make` o pasando el archivo del token como argumento:

```bash
make run
# o bien:
./bot token.txt
```

Para detener la ejecución del bot en la terminal, presioná `Ctrl + C`.

### 5. Limpiar archivos generados

Para eliminar el ejecutable compilado y el archivo de registro local:

```bash
make clean
```

---

## Ejemplo de funcionamiento

Al enviar mensajes desde Telegram al bot, este responde en el chat y guarda el intercambio en `Registro.txt` con el siguiente formato:

```text
1700000000   JuanPepe:    Hola
1700000000   bot:    Hola, JuanPepe
1700000015   JuanPepe:    Chau
1700000015   bot:    Chau JuanPepe, hasta luego!
```