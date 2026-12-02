#ifndef PRODUIT_H
#define PRODUIT_H

#include "type.h"

void ajouterProduit(Boutique *b);
void modifierProduit(Boutique *b);
void supprimerProduit(Boutique *b);
void afficherProduits(const Boutique *b);
void rechercherProduit(const Boutique *b);

Produit *trouverProduit(Boutique *b, const char *reference);
int referenceExiste(const Boutique *b, const char *reference);

#endif