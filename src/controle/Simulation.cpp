#include "controle/Simulation.h"

#include <algorithm>
#include <chrono>
#include <stdexcept>
#include <thread>
#include <utility>

namespace {
// Pendant une attente, on rend la main à la vue au moins toutes les 10 ms :
// une fenêtre reste ainsi réactive au clavier même avec un long délai.
const std::chrono::milliseconds ATTENTE_MAX(10);
}  // namespace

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
    using Horloge = std::chrono::steady_clock;

    vue->afficher(jeu);  // état initial
    Horloge::time_point derniereIteration = Horloge::now();

    while (vue->estOuverte() && !estTerminee()) {
        vue->gererEvenements(*this);
        if (!vue->estOuverte()) {
            break;  // l'utilisateur a fermé la vue pendant les événements
        }

        auto ecoule = Horloge::now() - derniereIteration;
        bool delaiEcoule = ecoule >= std::chrono::milliseconds(delaiMs);

        if ((!enPause && delaiEcoule) || unPasDemande) {
            jeu.iterer();
            vue->afficher(jeu);
            derniereIteration = Horloge::now();
            unPasDemande = false;
        } else {
            // Rien à calculer pour l'instant : on attend un peu sans bloquer la vue.
            auto reste = std::chrono::milliseconds(delaiMs)
                         - std::chrono::duration_cast<std::chrono::milliseconds>(ecoule);
            std::chrono::milliseconds attente =
                enPause ? ATTENTE_MAX : std::max(std::chrono::milliseconds(1), std::min(reste, ATTENTE_MAX));
            std::this_thread::sleep_for(attente);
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

void Simulation::basculerPause() {
    enPause = !enPause;
}

bool Simulation::estEnPause() const {
    return enPause;
}

void Simulation::demanderUnPas() {
    if (enPause) {
        unPasDemande = true;
    }
}

bool Simulation::estTerminee() const {
    return (arretSurStabilite && jeu.estStable()) || jeu.getIteration() >= nbIterationsMax;
}

void Simulation::setArretSurStabilite(bool actif) {
    arretSurStabilite = actif;
}

const Grille& Simulation::getGrille() const {
    return jeu.getGrille();
}

void Simulation::placerCellule(int l, int c, std::unique_ptr<Cellule> cellule) {
    jeu.placerCellule(l, c, std::move(cellule));
}
