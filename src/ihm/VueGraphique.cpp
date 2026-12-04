#include "ihm/VueGraphique.h"

#include "controle/Simulation.h"
#include "metier/Cellule.h"
#include "metier/Grille.h"
#include "metier/Jeu.h"

#include <algorithm>
#include <utility>
#include <stdexcept>

namespace {
const int TAILLE_FENETRE_VISEE = 800;  // en pixels
const int TAILLE_CASE_MIN = 1;
const int TAILLE_CASE_MAX = 20;
const int DELAI_MIN_MS = 10;
const int DELAI_MAX_MS = 2000;

const sf::Color COULEUR_FOND(25, 25, 35);
const sf::Color COULEUR_VIVANTE(235, 235, 235);
const sf::Color COULEUR_SPECIALE_VIVANTE(220, 80, 80);  // types ajoutés (obstacles...), vivants
const sf::Color COULEUR_SPECIALE_MORTE(110, 60, 60);    // types ajoutés, morts
}  // namespace

VueGraphique::VueGraphique(int nbLignes, int nbColonnes, int taille)
    : tailleCellule(taille), sommets(sf::Quads) {
    if (nbLignes <= 0 || nbColonnes <= 0 || taille <= 0) {
        throw std::invalid_argument("dimensions de fenêtre invalides");
    }
    fenetre.create(sf::VideoMode(static_cast<unsigned>(nbColonnes * taille),
                                 static_cast<unsigned>(nbLignes * taille)),
                   "Jeu de la vie", sf::Style::Titlebar | sf::Style::Close);
    fenetre.setFramerateLimit(120);
}

int VueGraphique::tailleCelluleConseillee(int nbLignes, int nbColonnes) {
    int plusGrandCote = std::max(nbLignes, nbColonnes);
    return std::clamp(TAILLE_FENETRE_VISEE / plusGrandCote, TAILLE_CASE_MIN, TAILLE_CASE_MAX);
}

void VueGraphique::afficher(const Jeu& jeu) {
    if (!fenetre.isOpen()) {
        return;
    }
    iteration = jeu.getIteration();
    dessiner(jeu.getGrille());
    mettreAJourTitre(enPause ? "PAUSE" : "");
}

void VueGraphique::gererEvenements(Simulation& simulation) {
    sf::Event evenement;
    while (fenetre.pollEvent(evenement)) {
        if (evenement.type == sf::Event::Closed) {
            fenetre.close();
            return;
        }
        if (evenement.type != sf::Event::KeyPressed) {
            continue;
        }
        switch (evenement.key.code) {
            case sf::Keyboard::Escape:
                fenetre.close();
                return;
            case sf::Keyboard::Space:
                simulation.basculerPause();
                break;
            case sf::Keyboard::Up:
                simulation.setDelai(std::max(DELAI_MIN_MS, simulation.getDelai() / 2));
                break;
            case sf::Keyboard::Down:
                simulation.setDelai(std::min(DELAI_MAX_MS, std::max(DELAI_MIN_MS, simulation.getDelai() * 2)));
                break;
            case sf::Keyboard::N:
                simulation.demanderUnPas();
                break;
            default:
                if (evenement.key.code >= sf::Keyboard::A && evenement.key.code <= sf::Keyboard::Z) {
                    char lettre = static_cast<char>('A' + (evenement.key.code - sf::Keyboard::A));
                    executerActionClavier(lettre, simulation);
                }
                break;
        }
    }

    // Le titre suit les changements faits au clavier (pause, vitesse).
    if (enPause != simulation.estEnPause() || delaiMs != simulation.getDelai()) {
        enPause = simulation.estEnPause();
        delaiMs = simulation.getDelai();
        mettreAJourTitre(enPause ? "PAUSE" : "");
    }
}

void VueGraphique::ajouterActionClavier(ActionClavier action) {
    if (action.touche < 'A' || action.touche > 'Z' || action.touche == 'N') {
        throw std::invalid_argument(std::string("touche d'action invalide : '") + action.touche + "'");
    }
    for (const ActionClavier& existante : actionsClavier) {
        if (existante.touche == action.touche) {
            throw std::invalid_argument(std::string("la touche '") + action.touche + "' est déjà utilisée");
        }
    }
    if (!action.executer) {
        throw std::invalid_argument("une action clavier doit avoir une fonction à exécuter");
    }
    actionsClavier.push_back(std::move(action));
}

bool VueGraphique::executerActionClavier(char touche, Simulation& simulation) {
    for (const ActionClavier& action : actionsClavier) {
        if (action.touche != touche) {
            continue;
        }
        const Grille& grille = simulation.getGrille();
        // Case sous la souris ; centre de la grille si la souris est hors de la fenêtre.
        sf::Vector2i souris = sf::Mouse::getPosition(fenetre);
        int ligne = souris.y / tailleCellule;
        int colonne = souris.x / tailleCellule;
        if (ligne < 0 || ligne >= grille.getNbLignes() || colonne < 0 || colonne >= grille.getNbColonnes()) {
            ligne = grille.getNbLignes() / 2;
            colonne = grille.getNbColonnes() / 2;
        }
        action.executer(simulation, ligne, colonne);
        dessiner(simulation.getGrille());  // montre tout de suite le changement, même en pause
        return true;
    }
    return false;
}

bool VueGraphique::estOuverte() const {
    return fenetre.isOpen();
}

void VueGraphique::terminer(const Jeu& jeu) {
    if (!fenetre.isOpen()) {
        return;
    }
    iteration = jeu.getIteration();
    mettreAJourTitre(jeu.estStable() ? "STABLE - Echap pour quitter" : "TERMINE - Echap pour quitter");

    // La fenêtre reste affichée jusqu'à ce que l'utilisateur la ferme.
    // waitEvent() endort le programme entre deux événements : pas de calcul inutile.
    sf::Event evenement;
    while (fenetre.isOpen() && fenetre.waitEvent(evenement)) {
        bool fermer = evenement.type == sf::Event::Closed
                      || (evenement.type == sf::Event::KeyPressed
                          && evenement.key.code == sf::Keyboard::Escape);
        if (fermer) {
            fenetre.close();
        } else {
            dessiner(jeu.getGrille());  // redessine si la fenêtre a été masquée
        }
    }
}

sf::Color VueGraphique::couleur(const Cellule& cellule) const {
    if (cellule.estObstacle()) {
        return cellule.estVivante() ? COULEUR_SPECIALE_VIVANTE : COULEUR_SPECIALE_MORTE;
    }
    return cellule.estVivante() ? COULEUR_VIVANTE : sf::Color::Transparent;
}

void VueGraphique::dessiner(const Grille& grille) {
    sommets.clear();
    const float t = static_cast<float>(tailleCellule);
    const float marge = (tailleCellule >= 4) ? 1.f : 0.f;  // fin quadrillage si les cases sont assez grandes

    for (int l = 0; l < grille.getNbLignes(); ++l) {
        for (int c = 0; c < grille.getNbColonnes(); ++c) {
            sf::Color coul = couleur(grille.getCellule(l, c));
            if (coul == sf::Color::Transparent) {
                continue;  // case morte : on garde la couleur de fond
            }
            float x = c * t;
            float y = l * t;
            sommets.append(sf::Vertex(sf::Vector2f(x, y), coul));
            sommets.append(sf::Vertex(sf::Vector2f(x + t - marge, y), coul));
            sommets.append(sf::Vertex(sf::Vector2f(x + t - marge, y + t - marge), coul));
            sommets.append(sf::Vertex(sf::Vector2f(x, y + t - marge), coul));
        }
    }

    fenetre.clear(COULEUR_FOND);
    fenetre.draw(sommets);
    fenetre.display();
}

void VueGraphique::mettreAJourTitre(const std::string& etat) {
    std::string titre = "Jeu de la vie - iteration " + std::to_string(iteration)
                        + " - delai " + std::to_string(delaiMs) + " ms";
    if (!etat.empty()) {
        titre += " - " + etat;
    }
    fenetre.setTitle(titre);
}
