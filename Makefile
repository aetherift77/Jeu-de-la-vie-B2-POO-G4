# Makefile du jeu de la vie
#   make        -> compile le jeu et les tests
#   make test   -> compile et lance les tests unitaires
#   make clean  -> supprime les fichiers compilés et les dossiers *_out
# Lancer le jeu : ./jeu_de_la_vie exemples/glider.txt console 4
#
# Organisation : tous les .h dans include/<module>/, tous les .cpp dans src/<module>/.
# -Iinclude permet d'écrire #include "metier/Grille.h" depuis n'importe quel fichier.

CXX      ?= g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2 -Iinclude
# Les bibliothèques se placent APRÈS les fichiers objets à l'édition de liens.
LIBS_SFML := -lsfml-graphics -lsfml-window -lsfml-system

BUILD := build

SRC_METIER   := $(wildcard src/metier/*.cpp)
SRC_IO       := $(wildcard src/io/*.cpp)
SRC_IHM      := $(wildcard src/ihm/*.cpp)
SRC_CONTROLE := $(wildcard src/controle/*.cpp)
SRC_TESTS    := $(wildcard src/tests/*.cpp)

OBJ_METIER   := $(SRC_METIER:%.cpp=$(BUILD)/%.o)
OBJ_IO       := $(SRC_IO:%.cpp=$(BUILD)/%.o)
OBJ_IHM      := $(SRC_IHM:%.cpp=$(BUILD)/%.o)
OBJ_CONTROLE := $(SRC_CONTROLE:%.cpp=$(BUILD)/%.o)
OBJ_TESTS    := $(SRC_TESTS:%.cpp=$(BUILD)/%.o)
OBJ_MAIN     := $(BUILD)/src/main.o

TOUS_LES_OBJ := $(OBJ_METIER) $(OBJ_IO) $(OBJ_IHM) $(OBJ_CONTROLE) $(OBJ_TESTS) $(OBJ_MAIN)

.PHONY: all test clean

all: jeu_de_la_vie tests_unitaires

# Mode console uniquement pour l'instant : pas encore besoin de SFML.
# ($(LIBS_SFML) sera ajouté ici avec le mode graphique, en phase 4.)
jeu_de_la_vie: $(OBJ_METIER) $(OBJ_IO) $(OBJ_IHM) $(OBJ_CONTROLE) $(OBJ_MAIN)
	$(CXX) $(CXXFLAGS) $^ -o $@

# Les tests n'ont pas besoin de SFML : le métier en est indépendant.
tests_unitaires: $(OBJ_METIER) $(OBJ_IO) $(OBJ_TESTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

test: tests_unitaires
	./tests_unitaires

# Un .cpp -> un .o, avec le suivi automatique des #include (-MMD -MP).
$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf $(BUILD) tests_unitaires jeu_de_la_vie *_out

-include $(TOUS_LES_OBJ:.o=.d)
