
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <math.h>
#include "utils.h"

/* Fonction pour saisir un entier */
int saisirEntier(char message[])
{
    char ligne[100];
    char *fin;
    long valeur;

    while (1)
    {
        printf("%s", message);

        if (fgets(ligne, sizeof(ligne), stdin) == NULL)
            return 0;

        if (strchr(ligne, '\n') == NULL && !feof(stdin))
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }

        errno = 0;
        valeur = strtol(ligne, &fin, 10);

        while (isspace((unsigned char)*fin))
            fin++;

        if (fin != ligne &&
            *fin == '\0' &&
            errno != ERANGE &&
            valeur >= INT_MIN &&
            valeur <= INT_MAX)
        {
            return (int)valeur;
        }

        printf("Saisie invalide ! Recommencez.\n");
    }
}

/* Les autres fonctions viennent ici */
/* Vider le reste d'une ligne */
static void viderTampon(void)
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}


/* Saisie sécurisée d'un prix */
float saisirPrixFloat(char message[])
{
    char ligne[100];
    char *fin;
    float prix;

    while (1)
    {
        printf("%s", message);

        if (fgets(ligne, sizeof(ligne), stdin) == NULL)
            return 0.0f;

        if (strchr(ligne, '\n') == NULL && !feof(stdin))
            viderTampon();

        errno = 0;
        prix = strtof(ligne, &fin);

        while (isspace((unsigned char)*fin))
            fin++;

        if (fin != ligne && *fin == '\0' &&
            errno != ERANGE && isfinite(prix) && prix >= 0)
        {
            return prix;
        }

        printf("Prix incorrect. Recommencez.\n");
    }
}

/* Saisie sécurisée d'une chaîne */
void saisirChaine(char message[], char chaine[], int taille)
{
    if (chaine == NULL || taille <= 0)
        return;

    printf("%s", message);

    if (fgets(chaine, taille, stdin) == NULL)
    {
        chaine[0] = '\0';
        return;
    }

    size_t longueur = strlen(chaine);

    if (longueur > 0 && chaine[longueur - 1] == '\n')
        chaine[longueur - 1] = '\0';
    else
        viderTampon();
}

/* Vérification d'une date */
int validerDate(Date d)
{
    if (d.annee < 2000 || d.annee > 2100 ||
        d.mois < 1 || d.mois > 12 ||
        d.jour < 1)
        return 0;

    int joursParMois[] =
    {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if ((d.annee % 4 == 0 && d.annee % 100 != 0) ||
        d.annee % 400 == 0)
        joursParMois[1] = 29;

    return d.jour <= joursParMois[d.mois - 1];
}

/* Vérification d'une adresse */
int validerAdresse(Adresse a)
{
    return strlen(a.rue) > 0 &&
           strlen(a.ville) > 0 &&
           strlen(a.codePostal) > 0 &&
           strlen(a.pays) > 0;
}

/* Vérification d'un email */
int validerEmail(char email[])
{
    if (email == NULL || strlen(email) == 0)
        return 0;

    char *arobase = strchr(email, '@');

    if (arobase == NULL || arobase == email)
        return 0;

    if (strchr(arobase + 1, '@') != NULL)
        return 0;

    char *point = strchr(arobase + 1, '.');

    if (point == NULL || point == arobase + 1 || point[1] == '\0')
        return 0;

    for (int i = 0; email[i] != '\0'; i++)
        if (isspace((unsigned char)email[i]))
            return 0;

    return 1;
}

/* Vérification du téléphone */
int validerTelephone(char telephone[])
{
    if (telephone == NULL || strlen(telephone) != 10)
        return 0;

    for (int i = 0; i < 10; i++)
        if (!isdigit((unsigned char)telephone[i]))
            return 0;

    return 1;
}

/* Vérifier si un email existe déjà */
int emailExiste(const Boutique *b, const char *email)
{
    if (b == NULL || email == NULL)
        return 0;

    for (int i = 0; i < b->nbClients; i++)
        if (strcmp(b->clients[i].email, email) == 0)
            return 1;

    return 0;
}

/* Vérifier si une référence existe déjà */
int referenceExiste(const Boutique *b, const char *reference)
{
    if (b == NULL || reference == NULL)
        return 0;

    for (int i = 0; i < b->nbProduits; i++)
        if (strcmp(b->produits[i].reference, reference) == 0)
            return 1;

    return 0;
}

/* Vérifier une quantité positive */
int validerQuantite(int quantite)
{
    return quantite > 0;
}

/* Vérifier la disponibilité du stock */
int stockDisponible(const Produit *p, int quantite)
{
    if (p == NULL || quantite <= 0)
        return 0;

    return p->quantiteStock >= quantite;
}

/* Effacer l'écran */
void effacerEcran(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif


}
