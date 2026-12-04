#ifndef REGISTRE_EXTENSIONS_H
#define REGISTRE_EXTENSIONS_H

#include "extensions/Extension.h"

#include <memory>
#include <string>
#include <vector>

// Liste des extensions compilées dans le programme.
// main l'interroge pour savoir quelles options existent ; il ne connaît
// aucune extension par son nom.
class RegistreExtensions {
public:
    // Lève std::invalid_argument si l'option est déjà prise ou mal formée.
    static void enregistrer(std::unique_ptr<Extension> extension);
    // nullptr si aucune extension n'a cette option.
    static const Extension* trouver(const std::string& option);
    // Toutes les extensions, triées par option.
    static std::vector<const Extension*> toutes();

private:
    static std::vector<std::unique_ptr<Extension>>& liste();
};

// Inscription automatique : dans le .cpp d'une extension, la ligne
//   static const EnregistrementExtension<ExtensionTorique> inscription;
// crée l'extension et l'ajoute au registre au démarrage du programme.
template <typename T>
struct EnregistrementExtension {
    EnregistrementExtension() { RegistreExtensions::enregistrer(std::make_unique<T>()); }
};

#endif
