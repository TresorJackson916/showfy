
#ifndef COMMANDE_H
#define COMMANDE_H

#include "type.h"

void ajouterCommande(Boutique *b);
void ajouterLigne(Boutique *b);
void supprimerLigne(Boutique *b);
void modifierStatut(Boutique *b);
void annulerCommande(Boutique *b);
void afficherCommandes(const Boutique *b);
void afficherCommande(const Boutique *b);

Commande *trouverCommande(Boutique *b, int numero);
void calculerMontants(Commande *c);

#endif