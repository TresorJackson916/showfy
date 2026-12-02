

#ifndef CLIENT_H
#define CLIENT_H

#include "type.h"

void ajouterClient(Boutique *b);
void modifierClient(Boutique *b);
void supprimerClient(Boutique *b);
void afficherClients(const Boutique *b);
void afficherClient(const Boutique *b);

Client *trouverClient(Boutique *b, int id);

#endif






