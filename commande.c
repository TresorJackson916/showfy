
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>

#include "commande.h"
#include "client.h"
#include "produit.h"

/* ============================================================
   1. FONCTIONS INTERNES DE RECHERCHE
   ============================================================ */

/* Recherche un client par son identifiant */
static int trouverClientCommande(CLIENT clients[], int nbClients,
                                int idClient)
{
    int i;

    if (clients == NULL || nbClients <= 0 || idClient <= 0)
        return -1;

    for (i = 0; i < nbClients; i++)
    {
        if (clients[i].idClient == idClient &&
            clients[i].actif == 1)
        {
            return i;
        }
    }

    return -1;
}

/* Recherche une commande chez un client */
static int trouverCommandeClient(CLIENT c, int numero)
{
    int i;

    if (c.commandes == NULL || c.nbCommandes <= 0)
        return -1;

    for (i = 0; i < c.nbCommandes; i++)
    {
        if (c.commandes[i].numero == numero)
            return i;
    }

    return -1;
}

/* Recherche un produit par sa reference */
static int trouverProduitCommande(PRODUIT produits[], int nbProduits,
                                 char reference[])
{
    int i;

    if (produits == NULL || reference == NULL)
        return -1;

    for (i = 0; i < nbProduits; i++)
    {
        if (strcmp(produits[i].reference, reference) == 0)
            return i;
    }

    return -1;
}

/* Recherche une ligne dans une commande */
static int trouverLigneCommande(COMMANDE c, char reference[])
{
    int i;

    if (c.lignes == NULL || reference == NULL)
        return -1;

    for (i = 0; i < c.nbLignes; i++)
    {
        if (strcmp(c.lignes[i].refProduit, reference) == 0)
            return i;
    }

    return -1;
}

/* Verification de la structure des lignes */
static int structureLignesValide(COMMANDE c)
{
    if (c.nbLignes < 0 || c.capaciteLignes < 0)
        return 0;

    if (c.nbLignes > c.capaciteLignes)
        return 0;

    if (c.nbLignes > 0 && c.lignes == NULL)
        return 0;

    return 1;
}

/* ============================================================
   2. VALIDATION DE LA DATE
   ============================================================ */

static int estBissextile(int annee)
{
    return (annee % 400 == 0 ||
           (annee % 4 == 0 && annee % 100 != 0));
}

static int dateValide(DATE d)
{
    int joursParMois[] =
    {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (d.annee < 1900 || d.mois < 1 || d.mois > 12)
        return 0;

    if (estBissextile(d.annee))
        joursParMois[1] = 29;

    if (d.jour < 1 || d.jour > joursParMois[d.mois - 1])
        return 0;

    return 1;
}

/* ============================================================
   3. VALIDATION D'UNE COMMANDE
   ============================================================ */

void verifierCommande(COMMANDE c, char message[])
{
    if (message == NULL)
        return;

    message[0] = '\0';

    if (c.numero <= 0 || c.idClient <= 0)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    if (!dateValide(c.dateCommande))
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    if (strcmp(c.statut, STATUT_EN_COURS) != 0 &&
        strcmp(c.statut, STATUT_EXPEDIEE) != 0 &&
        strcmp(c.statut, STATUT_LIVREE) != 0 &&
        strcmp(c.statut, STATUT_ANNULEE) != 0)
    {
        strcpy(message, MSG_ERREUR_STATUT);
        return;
    }

    if (c.tauxRemise != 0 &&
        c.tauxRemise != 5 &&
        c.tauxRemise != 10 &&
        c.tauxRemise != 15)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    if (c.fraisPort != 0 && c.fraisPort != 5.90f)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    if (!structureLignesValide(c))
    {
        strcpy(message, MSG_ERREUR_STRUCTURE);
        return;
    }

    strcpy(message, MSG_SUCCES_COMMANDE_VALIDE);
}

/* ============================================================
   4. VERIFICATION DE L'UNICITE DU NUMERO
   ============================================================ */

int numeroCommandeExiste(CLIENT clients[], int nbClients,
                        int numero, char message[])
{
    int i, j;

    if (message == NULL)
        return 0;

    message[0] = '\0';

    if (clients == NULL || nbClients <= 0)
    {
        strcpy(message, MSG_ERREUR_CLIENT_NULL);
        return 0;
    }

    if (numero <= 0)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return 0;
    }

    for (i = 0; i < nbClients; i++)
    {
        if (clients[i].commandes == NULL)
            continue;

        for (j = 0; j < clients[i].nbCommandes; j++)
        {
            if (clients[i].commandes[j].numero == numero)
            {
                strcpy(message, MSG_ERREUR_DOUBLON);
                return 0;
            }
        }
    }

    strcpy(message, MSG_SUCCES_NUMERO_DISPONIBLE);
    return 1;
}

/* ============================================================
   5. CALCUL DES MONTANTS
   ============================================================ */

void calculerMontantsCommande(COMMANDE *c, char message[])
{
    int i;
    float brutHT = 0.0f;

    if (message == NULL)
        return;

    message[0] = '\0';

    if (c == NULL)
    {
        strcpy(message, MSG_ERREUR_COMMANDE_NULL);
        return;
    }

    if (!structureLignesValide(*c))
    {
        strcpy(message, MSG_ERREUR_STRUCTURE);
        return;
    }

    for (i = 0; i < c->nbLignes; i++)
    {
        if (c->lignes[i].quantite <= 0 ||
            c->lignes[i].prixUnitaireHT < 0)
        {
            strcpy(message, MSG_ERREUR_PARAMETRES);
            return;
        }

        c->lignes[i].sousTotalHT =
            c->lignes[i].quantite *
            c->lignes[i].prixUnitaireHT;

        brutHT += c->lignes[i].sousTotalHT;
    }

    c->montantBrutHT = brutHT;

    c->montantRemise =
        c->montantBrutHT * c->tauxRemise / 100.0f;

    c->montantHT =
        c->montantBrutHT - c->montantRemise;

    c->montantTVA = c->montantHT * 0.20f;

    c->montantTTC =
        c->montantHT + c->montantTVA + c->fraisPort;

    strcpy(message, MSG_SUCCES_MONTANTS_CALCULES);
}

/* ============================================================
   6. AJOUT D'UNE COMMANDE
   ============================================================ */

void ajouterCommande(CLIENT clients[], int nbClients,
                    int idClient, int numero,
                    DATE dateCommande, float tauxRemise,
                    float fraisPort, ADRESSE adresseLivraison,
                    char message[])
{
    int indiceClient;
    COMMANDE nouvelleCommande;
    CLIENT *client;

    if (message == NULL)
        return;

    message[0] = '\0';

    if (clients == NULL || nbClients <= 0)
    {
        strcpy(message, MSG_ERREUR_CLIENT_NULL);
        return;
    }

    indiceClient = trouverClientCommande(clients, nbClients, idClient);

    if (indiceClient == -1)
    {
        strcpy(message, MSG_ERREUR_CLIENT_NULL);
        return;
    }

    client = &clients[indiceClient];

    if (numero <= 0 || !dateValide(dateCommande))
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    if (tauxRemise != 0 && tauxRemise != 5 &&
        tauxRemise != 10 && tauxRemise != 15)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    if (fraisPort != 0 && fraisPort != 5.90f)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    if (numeroCommandeExiste(clients, nbClients, numero, message) == 0)
        return;

    /* Verification de la structure du tableau */
    if (client->nbCommandes < 0 ||
        client->capaciteCommandes < 0 ||
        client->nbCommandes > client->capaciteCommandes ||
        (client->nbCommandes > 0 && client->commandes == NULL))
    {
        strcpy(message, MSG_ERREUR_STRUCTURE);
        return;
    }

    /* Agrandissement du tableau si necessaire */
    if (client->nbCommandes == client->capaciteCommandes)
    {
        int nouvelleCapacite;
        COMMANDE *nouveauTableau;

        if (client->capaciteCommandes == 0)
            nouvelleCapacite = 4;
        else
        {
            if (client->capaciteCommandes > INT_MAX / 2)
            {
                strcpy(message, MSG_ERREUR_CAPACITE);
                return;
            }

            nouvelleCapacite = client->capaciteCommandes * 2;
        }

        nouveauTableau = realloc(
            client->commandes,
            (size_t)nouvelleCapacite * sizeof(COMMANDE));

        if (nouveauTableau == NULL)
        {
            strcpy(message, MSG_ERREUR_ALLOCATION);
            return;
        }

        client->commandes = nouveauTableau;
        client->capaciteCommandes = nouvelleCapacite;
    }

    /* Initialisation de la nouvelle commande */
    memset(&nouvelleCommande, 0, sizeof(COMMANDE));

    nouvelleCommande.numero = numero;
    nouvelleCommande.idClient = idClient;
    nouvelleCommande.dateCommande = dateCommande;

    strcpy(nouvelleCommande.statut, STATUT_EN_COURS);

    nouvelleCommande.nbLignes = 0;
    nouvelleCommande.capaciteLignes = 0;
    nouvelleCommande.lignes = NULL;

    nouvelleCommande.tauxRemise = tauxRemise;
    nouvelleCommande.fraisPort = fraisPort;
    nouvelleCommande.adresseLivraison = adresseLivraison;

    nouvelleCommande.montantBrutHT = 0;
    nouvelleCommande.montantRemise = 0;
    nouvelleCommande.montantHT = 0;
    nouvelleCommande.montantTVA = 0;
    nouvelleCommande.montantTTC = fraisPort;

    /* Enregistrement de la commande */
    client->commandes[client->nbCommandes] = nouvelleCommande;
    client->nbCommandes++;

    strcpy(message, MSG_SUCCES_COMMANDE_AJOUTEE);
}


/* ============================================================
   7. AJOUT D'UNE LIGNE DE COMMANDE
   ============================================================ */

void ajouterLigneCommande(CLIENT clients[], int nbClients,
                         int idClient, int numero,
                         char reference[], int quantite,
                         PRODUIT produits[], int nbProduits,
                         char message[])
{
    int indiceClient;
    int indiceCommande;
    int indiceProduit;
    int indiceLigne;
    CLIENT *client;
    COMMANDE *commande;
    PRODUIT *produit;
    LIGNECOMMANDE nouvelleLigne;
    LIGNECOMMANDE *nouveauTableau;
    int nouvelleCapacite;

    if (message == NULL)
        return;

    message[0] = '\0';

    if (clients == NULL || reference == NULL ||
        produits == NULL || nbProduits <= 0)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    if (quantite <= 0)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    indiceClient = trouverClientCommande(clients, nbClients, idClient);

    if (indiceClient == -1)
    {
        strcpy(message, MSG_ERREUR_CLIENT_NULL);
        return;
    }

    client = &clients[indiceClient];

    indiceCommande = trouverCommandeClient(*client, numero);

    if (indiceCommande == -1)
    {
        strcpy(message, MSG_ERREUR_COMMANDE_INTROUVABLE);
        return;
    }

    commande = &client->commandes[indiceCommande];

    if (strcmp(commande->statut, STATUT_EN_COURS) != 0)
    {
        strcpy(message, MSG_ERREUR_STATUT);
        return;
    }

    indiceProduit = trouverProduitCommande(
        produits, nbProduits, reference);

    if (indiceProduit == -1)
    {
        strcpy(message, MSG_ERREUR_PRODUIT_NULL);
        return;
    }

    produit = &produits[indiceProduit];

    if (produit->actif != 1)
    {
        strcpy(message, MSG_ERREUR_PRODUIT_INACTIF);
        return;
    }

    if (produit->quantiteStock < quantite)
    {
        strcpy(message, MSG_ERREUR_STOCK_INSUFFISANT);
        return;
    }

    indiceLigne = trouverLigneCommande(*commande, reference);

    if (indiceLigne != -1)
    {
        strcpy(message, MSG_ERREUR_LIGNE_EXISTANTE);
        return;
    }

    if (!structureLignesValide(*commande))
    {
        strcpy(message, MSG_ERREUR_STRUCTURE);
        return;
    }

    /* Agrandissement du tableau des lignes */
    if (commande->nbLignes == commande->capaciteLignes)
    {
        if (commande->capaciteLignes == 0)
            nouvelleCapacite = 4;
        else
        {
            if (commande->capaciteLignes > INT_MAX / 2)
            {
                strcpy(message, MSG_ERREUR_CAPACITE);
                return;
            }

            nouvelleCapacite = commande->capaciteLignes * 2;
        }

        nouveauTableau = realloc(
            commande->lignes,
            (size_t)nouvelleCapacite * sizeof(LIGNECOMMANDE));

        if (nouveauTableau == NULL)
        {
            strcpy(message, MSG_ERREUR_ALLOCATION);
            return;
        }

        commande->lignes = nouveauTableau;
        commande->capaciteLignes = nouvelleCapacite;
    }

    /* Creation de la ligne */
    memset(&nouvelleLigne, 0, sizeof(LIGNECOMMANDE));

    strcpy(nouvelleLigne.refProduit, produit->reference);
    strcpy(nouvelleLigne.designation, produit->designation);

    nouvelleLigne.quantite = quantite;
    nouvelleLigne.prixUnitaireHT = produit->prixUnitaireHT;

    nouvelleLigne.sousTotalHT =
        quantite * produit->prixUnitaireHT;

    /* Ajout */
    commande->lignes[commande->nbLignes] = nouvelleLigne;
    commande->nbLignes++;

    /* Calcul des montants */
    calculerMontantsCommande(commande, message);

    if (strcmp(message, MSG_SUCCES_MONTANTS_CALCULES) != 0)
    {
        commande->nbLignes--;
        return;
    }

    /* Mise a jour du stock */
    produit->quantiteStock -= quantite;

    strcpy(message, MSG_SUCCES_LIGNE_AJOUTEE);
}


/* ============================================================
   8. SUPPRESSION D'UNE LIGNE DE COMMANDE
   ============================================================ */

void supprimerLigneCommande(CLIENT clients[], int nbClients,
                          int idClient, int numero,
                          char reference[],
                          PRODUIT produits[], int nbProduits,
                          char message[])
{
    int indiceClient;
    int indiceCommande;
    int indiceLigne;
    int indiceProduit;
    int i;

    CLIENT *client;
    COMMANDE *commande;
    PRODUIT *produit;
    LIGNECOMMANDE ligneSupprimee;

    if (message == NULL)
        return;

    message[0] = '\0';

    if (clients == NULL || reference == NULL)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    indiceClient = trouverClientCommande(clients, nbClients, idClient);

    if (indiceClient == -1)
    {
        strcpy(message, MSG_ERREUR_CLIENT_NULL);
        return;
    }

    client = &clients[indiceClient];

    indiceCommande = trouverCommandeClient(*client, numero);

    if (indiceCommande == -1)
    {
        strcpy(message, MSG_ERREUR_COMMANDE_INTROUVABLE);
        return;
    }

    commande = &client->commandes[indiceCommande];

    if (strcmp(commande->statut, STATUT_EN_COURS) != 0)
    {
        strcpy(message, MSG_ERREUR_STATUT);
        return;
    }

    indiceLigne = trouverLigneCommande(*commande, reference);

    if (indiceLigne == -1)
    {
        strcpy(message, MSG_ERREUR_LIGNE_INTROUVABLE);
        return;
    }

    indiceProduit = trouverProduitCommande(
        produits, nbProduits, reference);

    if (indiceProduit == -1)
    {
        strcpy(message, MSG_ERREUR_PRODUIT_NULL);
        return;
    }

    produit = &produits[indiceProduit];

    ligneSupprimee = commande->lignes[indiceLigne];

    /* Restauration du stock */
    if (produit->quantiteStock > INT_MAX - ligneSupprimee.quantite)
    {
        strcpy(message, MSG_ERREUR_CAPACITE);
        return;
    }

    produit->quantiteStock += ligneSupprimee.quantite;

    /* Decalage des lignes */
    for (i = indiceLigne; i < commande->nbLignes - 1; i++)
    {
        commande->lignes[i] = commande->lignes[i + 1];
    }

    commande->nbLignes--;

    /* Recalcul */
    calculerMontantsCommande(commande, message);

    if (strcmp(message, MSG_SUCCES_MONTANTS_CALCULES) != 0)
    {
        /* Annulation de la suppression */
        for (i = commande->nbLignes; i > indiceLigne; i--)
        {
            commande->lignes[i] = commande->lignes[i - 1];
        }

        commande->lignes[indiceLigne] = ligneSupprimee;
        commande->nbLignes++;

        produit->quantiteStock -= ligneSupprimee.quantite;
        return;
    }

    strcpy(message, MSG_SUCCES_LIGNE_SUPPRIMEE);
}

/* =========================================================
   PARTIE 3 : MODIFICATION, ANNULATION, RECHERCHE ET AFFICHAGE
   ========================================================= */


/* ---------------------------------------------------------
   1. MODIFIER LE STATUT D'UNE COMMANDE
   --------------------------------------------------------- */

void modifierStatutCommande(CLIENT clients[], int nbClients,
                           int idClient, int numero,
                           char nouveauStatut[], char message[])
{
    int indiceClient;
    int indiceCommande;

    if (message == NULL)
        return;

    message[0] = '\0';

    if (clients == NULL || nbClients <= 0 || nouveauStatut == NULL)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    indiceClient = trouverClientCommande(clients, nbClients, idClient);

    if (indiceClient == -1)
    {
        strcpy(message, MSG_ERREUR_CLIENT_NULL);
        return;
    }

    indiceCommande = trouverCommandeClient(clients[indiceClient], numero);

    if (indiceCommande == -1)
    {
        strcpy(message, MSG_ERREUR_COMMANDE_NULL);
        return;
    }

    COMMANDE *c = &clients[indiceClient].commandes[indiceCommande];

    /* Transition : EN_COURS -> EXPEDIEE */
    if (strcmp(c->statut, STATUT_EN_COURS) == 0 &&
        strcmp(nouveauStatut, STATUT_EXPEDIEE) == 0)
    {
        if (c->nbLignes <= 0)
        {
            strcpy(message, MSG_ERREUR_TRANSITION_STATUT);
            return;
        }

        strcpy(c->statut, STATUT_EXPEDIEE);
    }

    /* Transition : EXPEDIEE -> LIVREE */
    else if (strcmp(c->statut, STATUT_EXPEDIEE) == 0 &&
             strcmp(nouveauStatut, STATUT_LIVREE) == 0)
    {
        strcpy(c->statut, STATUT_LIVREE);
    }

    /* Toute autre transition est interdite */
    else
    {
        strcpy(message, MSG_ERREUR_TRANSITION_STATUT);
        return;
    }

    strcpy(message, MSG_STATUT_MODIFIE);
}


/* ---------------------------------------------------------
   2. ANNULER UNE COMMANDE ET RESTITUER LE STOCK
   --------------------------------------------------------- */

void annulerCommande(CLIENT clients[], int nbClients,
                    int idClient, int numero,
                    PRODUIT produits[], int nbProduits,
                    char message[])
{
    int indiceClient;
    int indiceCommande;
    int i;
    int indiceProduit;

    if (message == NULL)
        return;

    message[0] = '\0';

    if (clients == NULL || produits == NULL ||
        nbClients <= 0 || nbProduits <= 0)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    indiceClient = trouverClientCommande(clients, nbClients, idClient);

    if (indiceClient == -1)
    {
        strcpy(message, MSG_ERREUR_CLIENT_NULL);
        return;
    }

    indiceCommande = trouverCommandeClient(clients[indiceClient], numero);

    if (indiceCommande == -1)
    {
        strcpy(message, MSG_ERREUR_COMMANDE_NULL);
        return;
    }

    COMMANDE *c = &clients[indiceClient].commandes[indiceCommande];

    /* Seules les commandes EN_COURS peuvent être annulées */
    if (strcmp(c->statut, STATUT_EN_COURS) != 0)
    {
        strcpy(message, MSG_ERREUR_ANNULATION);
        return;
    }

    /* Vérifier la structure des lignes */
    if (!structureLignesValide(*c))
    {
        strcpy(message, MSG_ERREUR_STRUCTURE);
        return;
    }

    /*
       Première étape : vérifier que tous les produits existent
       et que leur stock peut être augmenté sans dépassement.
       On ne modifie rien tant que toutes les vérifications
       ne sont pas terminées.
    */

    for (i = 0; i < c->nbLignes; i++)
    {
        indiceProduit = trouverProduitCommande(
            produits,
            nbProduits,
            c->lignes[i].refProduit
        );

        if (indiceProduit == -1)
        {
            strcpy(message, MSG_ERREUR_PRODUIT_NULL);
            return;
        }

        if (c->lignes[i].quantite <= 0 ||
            produits[indiceProduit].quantiteStock >
            INT_MAX - c->lignes[i].quantite)
        {
            strcpy(message, MSG_ERREUR_STOCK);
            return;
        }
    }

    /*
       Deuxième étape : restituer les quantités au stock.
    */

    for (i = 0; i < c->nbLignes; i++)
    {
        indiceProduit = trouverProduitCommande(
            produits,
            nbProduits,
            c->lignes[i].refProduit
        );

        produits[indiceProduit].quantiteStock +=
            c->lignes[i].quantite;
    }

    /* Modifier le statut de la commande */
    strcpy(c->statut, STATUT_ANNULEE);

    strcpy(message, MSG_SUCCES_COMMANDE_ANNULEE);
}


/* ---------------------------------------------------------
   3. RECHERCHER UNE COMMANDE PAR SON NUMERO
   --------------------------------------------------------- */

void rechercherCommande(CLIENT clients[], int nbClients,
                      int numero, char message[])
{
    int i;
    int j;

    if (message == NULL)
        return;

    message[0] = '\0';

    if (clients == NULL || nbClients <= 0 || numero <= 0)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    for (i = 0; i < nbClients; i++)
    {
        if (clients[i].commandes == NULL)
            continue;

        for (j = 0; j < clients[i].nbCommandes; j++)
        {
            if (clients[i].commandes[j].numero == numero)
            {
                afficherCommande(clients[i].commandes[j]);

                strcpy(message, MSG_SUCCES_RECHERCHE);
                return;
            }
        }
    }

    strcpy(message, MSG_ERREUR_COMMANDE_INTROUVABLE);
}


/* ---------------------------------------------------------
   4. AFFICHER UNE COMMANDE
   --------------------------------------------------------- */

void afficherCommande(COMMANDE c)
{
    int i;

    printf("\n");
    printf("============================================\n");
    printf("          DETAIL DE LA COMMANDE\n");
    printf("============================================\n");

    printf("Numero de commande : %d\n", c.numero);
    printf("Identifiant client : %d\n", c.idClient);

    printf("Date de commande : %02d/%02d/%04d\n",
           c.dateCommande.jour,
           c.dateCommande.mois,
           c.dateCommande.annee);

    printf("Statut : %s\n", c.statut);

    printf("--------------------------------------------\n");
    printf("              LIGNES DE COMMANDE\n");
    printf("--------------------------------------------\n");

    if (c.nbLignes == 0)
    {
        printf("Aucune ligne dans cette commande.\n");
    }
    else
    {
        for (i = 0; i < c.nbLignes; i++)
        {
            printf("\nLigne %d\n", i + 1);

            printf("Reference produit : %s\n",
                   c.lignes[i].refProduit);

            printf("Designation : %s\n",
                   c.lignes[i].designation);

            printf("Quantite : %d\n",
                   c.lignes[i].quantite);

            printf("Prix unitaire HT : %.2f EUR\n",
                   c.lignes[i].prixUnitaireHT);

            printf("Sous-total HT : %.2f EUR\n",
                   c.lignes[i].sousTotalHT);
        }
    }

    printf("\n--------------------------------------------\n");
    printf("             RECAPITULATIF\n");
    printf("--------------------------------------------\n");

    printf("Montant brut HT : %.2f EUR\n",
           c.montantBrutHT);

    printf("Taux de remise : %.2f %%\n",
           c.tauxRemise);

    printf("Montant de la remise : %.2f EUR\n",
           c.montantRemise);

    printf("Montant HT apres remise : %.2f EUR\n",
           c.montantHT);

    printf("Montant TVA : %.2f EUR\n",
           c.montantTVA);

    printf("Frais de port : %.2f EUR\n",
           c.fraisPort);

    printf("Montant TTC : %.2f EUR\n",
           c.montantTTC);

    printf("============================================\n");
}


/* ---------------------------------------------------------
   5. AFFICHER TOUTES LES COMMANDES DE LA BOUTIQUE
   --------------------------------------------------------- */

void afficherToutesCommandes(CLIENT clients[], int nbClients)
{
    int i;
    int j;
    int nombreCommandes = 0;

    if (clients == NULL || nbClients <= 0)
    {
        printf("Erreur : aucun client disponible.\n");
        return;
    }

    printf("\n");
    printf("============================================\n");
    printf("          LISTE DE TOUTES LES COMMANDES\n");
    printf("============================================\n");

    for (i = 0; i < nbClients; i++)
    {
        if (clients[i].commandes == NULL)
            continue;

        for (j = 0; j < clients[i].nbCommandes; j++)
        {
            afficherCommande(clients[i].commandes[j]);

            nombreCommandes++;
        }
    }

    if (nombreCommandes == 0)
    {
        printf("Aucune commande enregistree.\n");
    }
    else
    {
        printf("\nNombre total de commandes : %d\n",
               nombreCommandes);
    }

    printf("============================================\n");
}


/* ---------------------------------------------------------
   6. DETRUIRE UNE COMMANDE
   --------------------------------------------------------- */

void detruireCommande(COMMANDE *c, char message[])
{
    if (message == NULL)
        return;

    message[0] = '\0';

    if (c == NULL)
    {
        strcpy(message, MSG_ERREUR_COMMANDE_NULL);
        return;
    }

    /* Liberer la memoire des lignes de commande */
    if (c->lignes != NULL)
    {
        free(c->lignes);
        c->lignes = NULL;
    }

    /* Reinitialiser les informations */
    c->nbLignes = 0;
    c->capaciteLignes = 0;

    c->montantBrutHT = 0.0f;
    c->montantRemise = 0.0f;
    c->montantHT = 0.0f;
    c->montantTVA = 0.0f;
    c->montantTTC = 0.0f;
    c->fraisPort = 0.0f;
    c->tauxRemise = 0.0f;

    c->numero = 0;
    c->idClient = 0;

    strcpy(c->statut, "");

    strcpy(message, "Commande detruite avec succes.");
}
