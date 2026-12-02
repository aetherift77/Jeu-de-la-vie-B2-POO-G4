# Makefile du jeu de la vie
#   make test   -> compile et lance les tests unitaires
#   make clean  -> supprime les fichiers compilés
#   make        -> compile le jeu et les tests
# Lancer le jeu : ./jeu_de_la_vie exemples/glider.txt console 4

CXX      ?= g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2
# Les bibliothèques se placent APRÈS les fichiers objets à l'édition de liens.
LIBS_SFML := -lsfml-graphics -lsfml-window -lsfml-system

BUILD := build

SRC_METIER := $(wildcard src/metier/*.cpp)
SRC_IO     := $(wildcard src/io/*.cpp)
SRC_TESTS  := $(wildcard tests/*.cpp)

OBJ_METIER := $(SRC_METIER:%.cpp=$(BUILD)/%.o)
OBJ_IO     := $(SRC_IO:%.cpp=$(BUILD)/%.o)
OBJ_TESTS  := $(SRC_TESTS:%.cpp=$(BUILD)/%.o)
OBJ_MAIN   := $(BUILD)/src/main.o

.PHONY: all test clean

all: jeu_de_la_vie tests_unitaires

# Mode console uniquement pour l'instant : pas encore besoin de SFML.
# ($(LIBS_SFML) sera ajouté ici avec le mode graphique.)
jeu_de_la_vie: $(OBJ_METIER) $(OBJ_IO) $(OBJ_MAIN)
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

-include $(OBJ_METIER:.o=.d) $(OBJ_IO:.o=.d) $(OBJ_TESTS:.o=.d) $(OBJ_MAIN:.o=.d)
