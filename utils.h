
#ifndef UTILS_H
#define UTILS_H

#include "type.h"

/* Fonctions de saisie */
int saisirEntier(char message[]);
float saisirPrixFloat(char message[]);
void saisirChaine(char message[], char chaine[], int taille);

/* Fonctions de validation */
int validerDate(Date d);
int validerAdresse(Adresse a);
int validerEmail(char email[]);
int validerTelephone(char telephone[]);
int validerQuantite(int quantite);

/* Vérification d'existence */
int emailExiste(const Boutique *b, const char *email);
int referenceExiste(const Boutique *b, const char *reference);

/* Vérification du stock */
int stockDisponible(const Produit *p, int quantite);

void effacerEcran(void);
int saisirEntier(char message[]);
#endif
