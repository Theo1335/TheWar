CC = g++
CFLAGS = -Wall -Wextra 
SRC = main.cpp Pion.cpp game.cpp joueur.cpp
TARGETS = prj

all: $(TARGETS)

prj: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o prj

clean:
	rm -f $(TARGETS)