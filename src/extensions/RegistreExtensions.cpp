#include "extensions/RegistreExtensions.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

// Liste créée au premier appel : les inscriptions automatiques peuvent donc avoir
// lieu avant main(), quel que soit l'ordre d'initialisation des fichiers.
std::vector<std::unique_ptr<Extension>>& RegistreExtensions::liste() {
    static std::vector<std::unique_ptr<Extension>> extensions;
    return extensions;
}

void RegistreExtensions::enregistrer(std::unique_ptr<Extension> extension) {
    if (!extension) {
        throw std::invalid_argument("extension nulle");
    }
    const std::string option = extension->option();
    if (option.size() < 3 || option.compare(0, 2, "--") != 0) {
        throw std::invalid_argument("l'option d'une extension doit commencer par -- : " + option);
    }
    if (trouver(option) != nullptr) {
        throw std::invalid_argument("deux extensions utilisent la même option : " + option);
    }
    liste().push_back(std::move(extension));
}

const Extension* RegistreExtensions::trouver(const std::string& option) {
    for (const auto& extension : liste()) {
        if (extension->option() == option) {
            return extension.get();
        }
    }
    return nullptr;
}

std::vector<const Extension*> RegistreExtensions::toutes() {
    std::vector<const Extension*> resultat;
    for (const auto& extension : liste()) {
        resultat.push_back(extension.get());
    }
    std::sort(resultat.begin(), resultat.end(),
              [](const Extension* a, const Extension* b) { return a->option() < b->option(); });
    return resultat;
}
