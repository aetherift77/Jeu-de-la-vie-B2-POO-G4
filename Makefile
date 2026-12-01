# Makefile du jeu de la vie
#   make test   -> compile et lance les tests unitaires
#   make clean  -> supprime les fichiers compilés
# Le programme principal (cible jeu_de_la_vie) arrive en phase 3,
# avec main.cpp, GestionnaireFichier et les vues.

CXX      ?= g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2
# Les bibliothèques se placent APRÈS les fichiers objets à l'édition de liens.
LIBS_SFML := -lsfml-graphics -lsfml-window -lsfml-system

BUILD := build

SRC_METIER := $(wildcard src/metier/*.cpp)
SRC_TESTS  := $(wildcard tests/*.cpp)

OBJ_METIER := $(SRC_METIER:%.cpp=$(BUILD)/%.o)
OBJ_TESTS  := $(SRC_TESTS:%.cpp=$(BUILD)/%.o)

.PHONY: all test clean

all: tests_unitaires

# Les tests n'ont pas besoin de SFML : le métier en est indépendant.
tests_unitaires: $(OBJ_METIER) $(OBJ_TESTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

test: tests_unitaires
	./tests_unitaires

# Un .cpp -> un .o, avec le suivi automatique des #include (-MMD -MP).
$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf $(BUILD) tests_unitaires jeu_de_la_vie

-include $(OBJ_METIER:.o=.d) $(OBJ_TESTS:.o=.d)
