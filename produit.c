


#include <stdio.h>
#include <string.h>

#include "produit.h"

/* ============================================
   1. VERIFICATION D'UN PRODUIT
   ============================================ */

void verifierProduit(PRODUIT p, char message[])
{
    if (message == NULL)
        return;

    message[0] = '\0';

    if (strlen(p.reference) == 0)
    {
        strcpy(message, "Erreur : la reference est obligatoire.");
        return;
    }

    if (strlen(p.designation) == 0)
    {
        strcpy(message, "Erreur : la designation est obligatoire.");
        return;
    }

    if (strlen(p.categorie) == 0)
    {
        strcpy(message, "Erreur : la categorie est obligatoire.");
        return;
    }

    if (p.prixUnitaireHT <= 0)
    {
        strcpy(message, "Erreur : le prix doit etre superieur a zero.");
        return;
    }

    if (p.quantiteStock < 0)
    {
        strcpy(message, "Erreur : le stock ne peut pas etre negatif.");
        return;
    }

    if (p.seuilAlerte < 0)
    {
        strcpy(message, "Erreur : le seuil d'alerte ne peut pas etre negatif.");
        return;
    }

    if (p.actif != 0 && p.actif != 1)
    {
        strcpy(message, "Erreur : statut du produit invalide.");
        return;
    }

    strcpy(message, MSG_SUCCES_PRODUIT_VALIDE);
}


/* ============================================
   2. VERIFICATION DE L'UNICITE DE LA REFERENCE
   ============================================ */

void referenceExiste(PRODUIT tab[], int n,
                    char reference[], char message[])
{
    int i;

    if (message == NULL)
        return;

    message[0] = '\0';

    if (tab == NULL || reference == NULL || n < 0)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    /* Recherche dans tous les produits,
       actifs ou inactifs */
    for (i = 0; i < n; i++)
    {
        if (strcmp(tab[i].reference, reference) == 0)
        {
            strcpy(message, MSG_ERREUR_REFERENCE_EXISTANTE);
            return;
        }
    }

    strcpy(message, MSG_SUCCES_REFERENCE_DISPONIBLE);
}


/* ============================================
   3. AJOUTER UN PRODUIT
   ============================================ */

void ajouterProduit(PRODUIT tab[], int *n, int tph,
                   PRODUIT p, char message[])
{
    char resultat[TAILLE_MESSAGE];

    if (message == NULL)
        return;

    message[0] = '\0';

    /* Vérification des paramètres */
    if (tab == NULL || n == NULL)
    {
        strcpy(message, "Erreur : tableau ou compteur invalide.");
        return;
    }

    /* Vérification du nombre de produits et de la capacité */
    if (*n < 0 || tph <= 0 || *n > tph)
    {
        strcpy(message, MSG_ERREUR_CAPACITE);
        return;
    }

    /* Vérification si le catalogue est plein */
    if (*n >= tph)
    {
        strcpy(message, "Erreur : le catalogue est plein.");
        return;
    }

    /* Le produit est actif lors de sa création */
    p.actif = 1;

    /* Vérification des informations du produit */
    verifierProduit(p, resultat);

    if (strncmp(resultat, "Erreur :", 8) == 0)
    {
        strcpy(message, resultat);
        return;
    }

    /* Vérification de l'unicité de la référence */
    referenceExiste(tab, *n, p.reference, resultat);

    if (strncmp(resultat, "Erreur :", 8) == 0)
    {
        strcpy(message, resultat);
        return;
    }

    /* Ajout du produit */
    tab[*n] = p;
    (*n)++;

    strcpy(message, MSG_SUCCES_PRODUIT_AJOUTE);
}


/* ============================================
   4. MODIFIER UN PRODUIT
   ============================================ */

void modifierProduit(PRODUIT tab[], int n,
                    char reference[], PRODUIT nouveauProduit,
                    char message[])
{
    int i;
    char resultat[TAILLE_MESSAGE];

    if (message == NULL)
        return;

    message[0] = '\0';

    /* Vérification des paramètres */
    if (tab == NULL || reference == NULL || n <= 0)
    {
        strcpy(message, "Erreur : catalogue invalide.");
        return;
    }

    /* Recherche du produit */
    for (i = 0; i < n; i++)
    {
        if (strcmp(tab[i].reference, reference) == 0)
        {
            /* Vérifier si le produit est actif */
            if (tab[i].actif == 0)
            {
                strcpy(message, MSG_ERREUR_PRODUIT_INACTIF);
                return;
            }

            /* Conservation du statut actif */
            nouveauProduit.actif = 1;

            /* Vérification des nouvelles informations */
            verifierProduit(nouveauProduit, resultat);

            if (strncmp(resultat, "Erreur :", 8) == 0)
            {
                strcpy(message, resultat);
                return;
            }

            /* Vérification de la nouvelle référence */
            if (strcmp(tab[i].reference,
                       nouveauProduit.reference) != 0)
            {
                referenceExiste(tab, n,
                               nouveauProduit.reference,
                               resultat);

                if (strncmp(resultat, "Erreur :", 8) == 0)
                {
                    strcpy(message, resultat);
                    return;
                }
            }

            /* Remplacement du produit */
            tab[i] = nouveauProduit;

            strcpy(message, MSG_SUCCES_PRODUIT_MODIFIE);
            return;
        }
    }

    strcpy(message, MSG_ERREUR_PRODUIT_INTROUVABLE);
}


/* ============================================
   5. SUPPRESSION LOGIQUE D'UN PRODUIT
   ============================================ */

void supprimerProduit(PRODUIT tab[], int n,
                     char reference[], char message[])
{
    int i;

    if (message == NULL)
        return;

    message[0] = '\0';

    /* Vérification des paramètres */
    if (tab == NULL || reference == NULL || n <= 0)
    {
        strcpy(message, "Erreur : catalogue invalide.");
        return;
    }

    /* Recherche du produit */
    for (i = 0; i < n; i++)
    {
        if (strcmp(tab[i].reference, reference) == 0)
        {
            /* Vérifier si le produit est déjà supprimé */
            if (tab[i].actif == 0)
            {
                strcpy(message, "Erreur : produit deja supprime.");
                return;
            }

            /* Suppression logique */
            tab[i].actif = 0;

            strcpy(message, MSG_SUCCES_PRODUIT_SUPPRIME);
            return;
        }
    }

    strcpy(message, MSG_ERREUR_PRODUIT_INTROUVABLE);
}


/* ============================================
   6. RECHERCHER UN PRODUIT
   ============================================ */

void rechercherProduit(PRODUIT tab[], int n,
                      char recherche[], char message[])
{
    int i;
    int trouve = 0;

    if (message == NULL)
        return;

    message[0] = '\0';

    /* Vérification des paramètres */
    if (tab == NULL || recherche == NULL || n <= 0)
    {
        strcpy(message, "Erreur : catalogue invalide.");
        return;
    }

    /* Vérification du critère de recherche */
    if (strlen(recherche) == 0)
    {
        strcpy(message, "Erreur : critere de recherche obligatoire.");
        return;
    }

    /* Parcourir les produits actifs */
    for (i = 0; i < n; i++)
    {
        if (tab[i].actif == 1)
        {
            /* Recherche par référence exacte
               ou par désignation partielle */
            if (strcmp(tab[i].reference, recherche) == 0 ||
                strstr(tab[i].designation, recherche) != NULL)
            {
                afficherProduit(tab[i]);
                trouve = 1;
            }
        }
    }

    if (trouve == 1)
    {
        strcpy(message, MSG_SUCCES_RECHERCHE);
    }
    else
    {
        strcpy(message, "Erreur : aucun produit trouve.");
    }
}


/* ============================================
   7. AFFICHER UN PRODUIT
   ============================================ */

void afficherProduit(PRODUIT p)
{
    printf("\n========== PRODUIT ==========\n");

    printf("Reference : %s\n", p.reference);
    printf("Designation : %s\n", p.designation);
    printf("Categorie : %s\n", p.categorie);

    printf("Prix unitaire HT : %.2f euros\n",
           p.prixUnitaireHT);

    printf("Quantite en stock : %d\n",
           p.quantiteStock);

    printf("Seuil d'alerte : %d\n",
           p.seuilAlerte);

    printf("Valeur totale du stock : %.2f euros\n",
           p.prixUnitaireHT * p.quantiteStock);

    if (p.actif == 1)
        printf("Statut : Actif\n");
    else
        printf("Statut : Supprime\n");

    printf("===========================\n");
}


/* ============================================
   8. AFFICHER TOUS LES PRODUITS ACTIFS
   ============================================ */

void afficherTousProduits(PRODUIT tab[], int n)
{
    int i;
    int trouve = 0;

    if (tab == NULL || n <= 0)
    {
        printf("Aucun produit a afficher.\n");
        return;
    }

    printf("\n======= CATALOGUE DES PRODUITS =======\n");

    /* Afficher uniquement les produits actifs */
    for (i = 0; i < n; i++)
    {
        if (tab[i].actif == 1)
        {
            afficherProduit(tab[i]);
            trouve = 1;
        }
    }

    if (!trouve)
        printf("Aucun produit actif dans le catalogue.\n");
}


/* ============================================
   9. VERIFIER LE STOCK
   ============================================ */

void verifierStock(PRODUIT tab[], int n)
{
    int i;
    int alerte = 0;

    if (tab == NULL || n <= 0)
    {
        printf("Aucun produit a verifier.\n");
        return;
    }

    printf("\n======= VERIFICATION DU STOCK =======\n");

    /* Parcourir les produits actifs */
    for (i = 0; i < n; i++)
    {
        if (tab[i].actif == 1 &&
            tab[i].quantiteStock <= tab[i].seuilAlerte)
        {
            printf("\nALERTE STOCK !\n");

            printf("Reference : %s\n", tab[i].reference);
            printf("Designation : %s\n", tab[i].designation);

            printf("Stock actuel : %d\n",
                   tab[i].quantiteStock);

            printf("Seuil d'alerte : %d\n",
                   tab[i].seuilAlerte);

            alerte = 1;
        }
    }

    if (!alerte)
        printf("Aucune alerte : tous les stocks sont suffisants.\n");
}
