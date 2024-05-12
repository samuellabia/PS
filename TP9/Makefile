# Liste des fichiers .c
SRC = $(wildcard *.c)

# Liste des exécutables
EXEC = $(SRC:.c=)

# Options de compilation
CFLAGS = -Wall -Wextra

# Règle par défaut
all: $(EXEC)

# Règle pour les exécutables
%: %.c
	$(CC) -o $@ $< $(CFLAGS)

# Règle pour exécuter les exécutables
run: $(EXEC)
	for exec in $^; do ./$$exec; done

# Règle pour nettoyer les fichiers générés
clean:
	rm -f $(EXEC)

