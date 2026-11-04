
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>

#include "boutique.h"


/* ============================================================
   1. FONCTIONS INTERNES
   ============================================================ */

/* Verification de la structure de la boutique */

static int boutiqueValide(const BOUTIQUE *b)
{
    if (b == NULL)
        return 0;

    if (b->nbProduits < 0 ||
        b->capaciteProduits < 0 ||
        b->nbProduits > b->capaciteProduits)
        return 0;

    if (b->nbClients < 0 ||
        b->capaciteClients < 0 ||
        b->nbClients > b->capaciteClients)
        return 0;

    if ((b->nbProduits > 0 && b->produits == NULL) ||
        (b->nbClients > 0 && b->clients == NULL))
        return 0;

    if (b->numeroSuivant <= 0 ||
        b->idClientSuivant <= 0)
        return 0;

    return 1;
}


/* Verification d'un message d'erreur */

static int messageEstErreur(const char message[])
{
    if (message == NULL)
        return 1;

    return strncmp(message, "Erreur :", 8) == 0;
}


/* Recherche d'un client actif par son identifiant */

static int trouverClientActif(BOUTIQUE *b, int idClient)
{
    int i;

    if (b == NULL || idClient <= 0)
        return -1;

    for (i = 0; i < b->nbClients; i++)
    {
        if (b->clients[i].idClient == idClient &&
            b->clients[i].actif == 1)
        {
            return i;
        }
    }

    return -1;
}


/* ============================================================
   2. INITIALISATION DE LA BOUTIQUE
   ============================================================ */

void initialiserBoutique(BOUTIQUE *b, char nom[])
{
    if (b == NULL || nom == NULL)
        return;

    /* Initialisation securisee du nom */
    strncpy(b->nom, nom, TAILLE_NOM_BOUTIQUE - 1);
    b->nom[TAILLE_NOM_BOUTIQUE - 1] = '\0';

    /* Tableau de produits */
    b->produits = NULL;
    b->nbProduits = 0;
    b->capaciteProduits = 0;

    /* Tableau de clients */
    b->clients = NULL;
    b->nbClients = 0;
    b->capaciteClients = 0;

    /* Compteurs automatiques */
    b->numeroSuivant = 1;
    b->idClientSuivant = 1;
}


/* ============================================================
   3. DESTRUCTION DE LA BOUTIQUE
   ============================================================ */

void detruireBoutique(BOUTIQUE *b, char message[])
{
    int i;

    if (message == NULL)
        return;

    message[0] = '\0';

    if (b == NULL)
    {
        strcpy(message, MSG_ERREUR_BOUTIQUE_NULL);
        return;
    }

    /* Verification des compteurs avant destruction */
    if (b->nbClients < 0 ||
        b->nbProduits < 0 ||
        b->capaciteClients < b->nbClients ||
        b->capaciteProduits < b->nbProduits ||
        (b->nbClients > 0 && b->clients == NULL) ||
        (b->nbProduits > 0 && b->produits == NULL))
    {
        strcpy(message, MSG_ERREUR_CAPACITE);
        return;
    }

    /* Destruction des donnees dynamiques des clients */
    for (i = 0; i < b->nbClients; i++)
    {
        detruireClient(&b->clients[i], message);

        if (messageEstErreur(message))
            return;
    }

    /* Liberation du tableau des clients */
    free(b->clients);
    b->clients = NULL;

    /* Liberation du tableau des produits */
    free(b->produits);
    b->produits = NULL;

    /* Reinitialisation de la boutique */
    b->nbProduits = 0;
    b->capaciteProduits = 0;

    b->nbClients = 0;
    b->capaciteClients = 0;

    b->numeroSuivant = 1;
    b->idClientSuivant = 1;

    b->nom[0] = '\0';

    strcpy(message, MSG_BOUTIQUE_DETRUITE);
}


/* ============================================================
   4. AJOUT D'UN PRODUIT
   ============================================================ */

void boutiqueAjouterProduit(BOUTIQUE *b, PRODUIT p, char message[])
{
    PRODUIT *nouveauTableau;
    int nouvelleCapacite;

    if (message == NULL)
        return;

    message[0] = '\0';

    if (!boutiqueValide(b))
    {
        strcpy(message, MSG_ERREUR_BOUTIQUE_NULL);
        return;
    }

    /* Agrandissement du tableau si necessaire */
    if (b->nbProduits == b->capaciteProduits)
    {
        if (b->capaciteProduits == 0)
        {
            nouvelleCapacite = 10;
        }
        else
        {
            if (b->capaciteProduits > INT_MAX / 2)
            {
                strcpy(message, MSG_ERREUR_CAPACITE);
                return;
            }

            nouvelleCapacite = b->capaciteProduits * 2;
        }

        /* Verification de la taille memoire */
        if ((size_t)nouvelleCapacite >
            SIZE_MAX / sizeof(PRODUIT))
        {
            strcpy(message, MSG_ERREUR_CAPACITE);
            return;
        }

        nouveauTableau = realloc(
            b->produits,
            (size_t)nouvelleCapacite * sizeof(PRODUIT));

        if (nouveauTableau == NULL)
        {
            strcpy(message, MSG_ERREUR_ALLOCATION);
            return;
        }

        b->produits = nouveauTableau;
        b->capaciteProduits = nouvelleCapacite;
    }

    /* Ajout du produit */
    ajouterProduit(
        b->produits,
        &b->nbProduits,
        b->capaciteProduits,
        p,
        message);
}


/* ============================================================
   5. MODIFICATION D'UN PRODUIT
   ============================================================ */

void boutiqueModifierProduit(BOUTIQUE *b, char reference[],
                            PRODUIT nouveauProduit, char message[])
{
    if (message == NULL)
        return;

    message[0] = '\0';

    if (!boutiqueValide(b))
    {
        strcpy(message, MSG_ERREUR_BOUTIQUE_NULL);
        return;
    }

    if (reference == NULL)
    {
        strcpy(message, MSG_ERREUR_PRODUIT_NULL);
        return;
    }

    modifierProduit(
        b->produits,
        b->nbProduits,
        reference,
        nouveauProduit,
        message);
}


/* ============================================================
   6. SUPPRESSION D'UN PRODUIT
   ============================================================ */

void boutiqueSupprimerProduit(BOUTIQUE *b, char reference[],
                             char message[])
{
    if (message == NULL)
        return;

    message[0] = '\0';

    if (!boutiqueValide(b))
    {
        strcpy(message, MSG_ERREUR_BOUTIQUE_NULL);
        return;
    }

    if (reference == NULL)
    {
        strcpy(message, MSG_ERREUR_PRODUIT_NULL);
        return;
    }

    supprimerProduit(
        b->produits,
        b->nbProduits,
        reference,
        message);
}


/* ============================================================
   7. AJOUT D'UN CLIENT
   ============================================================ */

void boutiqueAjouterClient(BOUTIQUE *b, CLIENT c, char message[])
{
    CLIENT *nouveauTableau;
    int nouvelleCapacite;
    int idAttribue;

    if (message == NULL)
        return;

    message[0] = '\0';

    if (!boutiqueValide(b))
    {
        strcpy(message, MSG_ERREUR_BOUTIQUE_NULL);
        return;
    }

    /* Verification de la capacite d'identification */
    if (b->idClientSuivant <= 0 ||
        b->idClientSuivant == INT_MAX)
    {
        strcpy(message, MSG_ERREUR_CAPACITE);
        return;
    }

    /* Agrandissement du tableau si necessaire */
    if (b->nbClients == b->capaciteClients)
    {
        if (b->capaciteClients == 0)
        {
            nouvelleCapacite = 10;
        }
        else
        {
            if (b->capaciteClients > INT_MAX / 2)
            {
                strcpy(message, MSG_ERREUR_CAPACITE);
                return;
            }

            nouvelleCapacite = b->capaciteClients * 2;
        }

        /* Verification de la taille memoire */
        if ((size_t)nouvelleCapacite >
            SIZE_MAX / sizeof(CLIENT))
        {
            strcpy(message, MSG_ERREUR_CAPACITE);
            return;
        }

        nouveauTableau = realloc(
            b->clients,
            (size_t)nouvelleCapacite * sizeof(CLIENT));

        if (nouveauTableau == NULL)
        {
            strcpy(message, MSG_ERREUR_ALLOCATION);
            return;
        }

        b->clients = nouveauTableau;
        b->capaciteClients = nouvelleCapacite;
    }

    /* Ajout du client */
    ajouterClient(
        b->clients,
        &b->nbClients,
        b->capaciteClients,
        c,
        message);

    /* Synchronisation apres ajout reussi */
    if (strcmp(message, MSG_CLIENT_AJOUTE) == 0)
    {
        idAttribue = b->clients[b->nbClients - 1].idClient;

        if (idAttribue >= b->idClientSuivant)
            b->idClientSuivant = idAttribue + 1;
    }
}


/* ============================================================
   8. MODIFICATION D'UN CLIENT
   ============================================================ */

void boutiqueModifierClient(BOUTIQUE *b, int idClient,
                            CLIENT nouveauClient, char message[])
{
    if (message == NULL)
        return;

    message[0] = '\0';

    if (!boutiqueValide(b))
    {
        strcpy(message, MSG_ERREUR_BOUTIQUE_NULL);
        return;
    }

    if (idClient <= 0)
    {
        strcpy(message, MSG_ERREUR_CLIENT_NULL);
        return;
    }

    modifierClient(
        b->clients,
        b->nbClients,
        idClient,
        nouveauClient,
        message);
}


/* ============================================================
   9. SUPPRESSION D'UN CLIENT
   ============================================================ */

void boutiqueSupprimerClient(BOUTIQUE *b, int idClient,
                             char message[])
{
    if (message == NULL)
        return;

    message[0] = '\0';

    if (!boutiqueValide(b))
    {
        strcpy(message, MSG_ERREUR_BOUTIQUE_NULL);
        return;
    }

    if (idClient <= 0)
    {
        strcpy(message, MSG_ERREUR_CLIENT_NULL);
        return;
    }

    supprimerClient(
        b->clients,
        b->nbClients,
        idClient,
        message);
}


/* ============================================================
   10. AJOUT D'UNE COMMANDE
   ============================================================ */

void boutiqueAjouterCommande(BOUTIQUE *b, int idClient,
                            DATE dateCommande, float tauxRemise,
                            float fraisPort, ADRESSE adresseLivraison,
                            char message[])
{
    int numero;
    int indiceClient;

    if (message == NULL)
        return;

    message[0] = '\0';

    if (!boutiqueValide(b))
    {
        strcpy(message, MSG_ERREUR_BOUTIQUE_NULL);
        return;
    }

    /* Verification du client */
    indiceClient = trouverClientActif(b, idClient);

    if (indiceClient == -1)
    {
        strcpy(message, MSG_ERREUR_CLIENT_NULL);
        return;
    }

    /* Verification du compteur */
    if (b->numeroSuivant <= 0 ||
        b->numeroSuivant == INT_MAX)
    {
        strcpy(message, MSG_ERREUR_CAPACITE);
        return;
    }

    /* Attribution automatique du numero */
    numero = b->numeroSuivant;

    /* Creation de la commande */
    ajouterCommande(
        b->clients,
        b->nbClients,
        idClient,
        numero,
        dateCommande,
        tauxRemise,
        fraisPort,
        adresseLivraison,
        message);

    /* Incrementation uniquement apres reussite */
    if (strcmp(message, MSG_COMMANDE_AJOUTEE) == 0)
        b->numeroSuivant++;
}


/* ============================================================
   11. AJOUT D'UNE LIGNE DE COMMANDE
   ============================================================ */

void boutiqueAjouterLigneCommande(BOUTIQUE *b, int idClient,
                                  int numero, char reference[],
                                  int quantite, char message[])
{
    if (message == NULL)
        return;

    message[0] = '\0';

    if (!boutiqueValide(b))
    {
        strcpy(message, MSG_ERREUR_BOUTIQUE_NULL);
        return;
    }

    if (reference == NULL)
    {
        strcpy(message, MSG_ERREUR_PRODUIT_NULL);
        return;
    }

    ajouterLigneCommande(
        b->clients,
        b->nbClients,
        idClient,
        numero,
        reference,
        quantite,
        b->produits,
        b->nbProduits,
        message);
}


/* ============================================================
   12. SUPPRESSION D'UNE LIGNE DE COMMANDE
   ============================================================ */

void boutiqueSupprimerLigneCommande(BOUTIQUE *b, int idClient,
                                    int numero, char reference[],
                                    char message[])
{
    if (message == NULL)
        return;

    message[0] = '\0';

    if (!boutiqueValide(b))
    {
        strcpy(message, MSG_ERREUR_BOUTIQUE_NULL);
        return;
    }

    if (reference == NULL)
    {
        strcpy(message, MSG_ERREUR_PRODUIT_NULL);
        return;
    }

    supprimerLigneCommande(
        b->clients,
        b->nbClients,
        idClient,
        numero,
        reference,
        b->produits,
        b->nbProduits,
        message);
}


/* ============================================================
   13. MODIFICATION DU STATUT D'UNE COMMANDE
   ============================================================ */

void boutiqueModifierStatutCommande(BOUTIQUE *b, int idClient,
                                    int numero, char nouveauStatut[],
                                    char message[])
{
    if (message == NULL)
        return;

    message[0] = '\0';

    if (!boutiqueValide(b))
    {
        strcpy(message, MSG_ERREUR_BOUTIQUE_NULL);
        return;
    }

    if (nouveauStatut == NULL)
    {
        strcpy(message, MSG_ERREUR_STATUT);
        return;
    }

    modifierStatutCommande(
        b->clients,
        b->nbClients,
        idClient,
        numero,
        nouveauStatut,
        message);
}


/* ============================================================
   14. ANNULATION D'UNE COMMANDE
   ============================================================ */

void boutiqueAnnulerCommande(BOUTIQUE *b, int idClient,
                             int numero, char message[])
{
    if (message == NULL)
        return;

    message[0] = '\0';

    if (!boutiqueValide(b))
    {
        strcpy(message, MSG_ERREUR_BOUTIQUE_NULL);
        return;
    }

    if (idClient <= 0 || numero <= 0)
    {
        strcpy(message, MSG_ERREUR_COMMANDE_NULL);
        return;
    }

    annulerCommande(
        b->clients,
        b->nbClients,
        idClient,
        numero,
        b->produits,
        b->nbProduits,
        message);
}
