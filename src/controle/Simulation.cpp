#include "controle/Simulation.h"

#include <chrono>
#include <stdexcept>
#include <thread>
#include <utility>

Simulation::Simulation(Jeu j, std::unique_ptr<IVue> v, int nbMax)
    : jeu(std::move(j)), vue(std::move(v)), nbIterationsMax(nbMax) {
    if (!vue) {
        throw std::invalid_argument("la simulation a besoin d'une vue");
    }
    if (nbMax <= 0) {
        throw std::invalid_argument("le nombre maximal d'itérations doit être strictement positif");
    }
}

void Simulation::lancer() {
    vue->afficher(jeu);  // état initial

    while (vue->estOuverte() && !estTerminee()) {
        vue->gererEvenements(*this);
        if (!vue->estOuverte()) {
            break;  // l'utilisateur a fermé la vue pendant les événements
        }

        jeu.iterer();
        vue->afficher(jeu);

        if (delaiMs > 0 && !estTerminee()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(delaiMs));
        }
    }

    vue->terminer(jeu);
}

void Simulation::setDelai(int ms) {
    if (ms < 0) {
        throw std::invalid_argument("le délai ne peut pas être négatif");
    }
    delaiMs = ms;
}

int Simulation::getDelai() const {
    return delaiMs;
}

bool Simulation::estTerminee() const {
    return jeu.estStable() || jeu.getIteration() >= nbIterationsMax;
}
