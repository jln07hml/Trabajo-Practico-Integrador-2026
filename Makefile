
CC      = gcc
CFLAGS  = -Wall -Wextra -g
CFLAGS  = -std=c99 -pedantic-errors -Wall -Wextra -g
LDFLAGS = -lcurl

TARGET  = bot
SRC     = tpI_final.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET) token.txt

clean:
	rm -f $(TARGET) *.o bot.log

.PHONY: all run clean
.PHONY: all run clean