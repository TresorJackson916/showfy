#ifndef STATISTIQUE_H
#define STATISTIQUE_H

#include "type.h"
void PalmaresProduits(const Boutique *b);
float ChiffreAffaires(Boutique *b);
int nombreCommandes(Boutique *b, char reference[]);
void palmaresClients(Boutique *b);
void afficherStatistiques(Boutique *b);
void StatistiquesCategories(Boutique *b);

#endif
