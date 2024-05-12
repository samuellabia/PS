# Définir le compilateur
CC = gcc

# Définir les options de compilation
CFLAGS = -Wall -Wextra -Werror

# Trouver tous les fichiers .c dans le répertoire courant
SOURCES = $(wildcard *.c)

# Générer les noms des fichiers exécutables
EXECUTABLES = $(SOURCES:.c=)

all: $(EXECUTABLES)

%: %.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(EXECUTABLES)

