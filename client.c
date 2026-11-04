

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "client.h"
#include "commande.h"


/* ============================================================
   1. VERIFICATION D'UN CLIENT
   ============================================================ */

void verifierClient(CLIENT c, char message[])
{
    int i;
    int positionArobase = -1;
    int positionPoint = -1;
    int longueurEmail;

    if (message == NULL)
        return;

    message[0] = '\0';

    /* Verification du nom */
    if (strlen(c.nom) == 0)
    {
        strcpy(message, "Erreur : le nom du client est obligatoire.");
        return;
    }

    /* Verification du prenom */
    if (strlen(c.prenom) == 0)
    {
        strcpy(message, "Erreur : le prenom du client est obligatoire.");
        return;
    }

    /* Verification de l'email */
    longueurEmail = strlen(c.email);

    if (longueurEmail == 0)
    {
        strcpy(message, "Erreur : l'adresse email est obligatoire.");
        return;
    }

    /* Recherche du caractere @ */
    for (i = 0; i < longueurEmail; i++)
    {
        if (c.email[i] == '@')
            positionArobase = i;

        if (c.email[i] == '.')
            positionPoint = i;
    }

    if (positionArobase <= 0 ||
        positionArobase == longueurEmail - 1)
    {
        strcpy(message, "Erreur : adresse email invalide.");
        return;
    }

    /* Le point doit se trouver apres le @ */
    if (positionPoint <= positionArobase + 1 ||
        positionPoint == longueurEmail - 1)
    {
        strcpy(message, "Erreur : adresse email invalide.");
        return;
    }

    /* Verification du telephone */
    if (strlen(c.telephone) != 10)
    {
        strcpy(message, "Erreur : le telephone doit contenir 10 chiffres.");
        return;
    }

    for (i = 0; c.telephone[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)c.telephone[i]))
        {
            strcpy(message, "Erreur : le telephone doit contenir uniquement des chiffres.");
            return;
        }
    }

    /* Verification de l'adresse */
    if (strlen(c.adresse.rue) == 0 ||
        strlen(c.adresse.ville) == 0 ||
        strlen(c.adresse.codePostal) == 0 ||
        strlen(c.adresse.pays) == 0)
    {
        strcpy(message, "Erreur : l'adresse du client est incomplete.");
        return;
    }

    /* Verification des points de fidelite */
    if (c.pointsFidelite < 0)
    {
        strcpy(message, "Erreur : les points de fidelite doivent etre positifs ou nuls.");
        return;
    }

    /* Verification du statut */
    if (c.actif != 0 && c.actif != 1)
    {
        strcpy(message, MSG_ERREUR_STRUCTURE);
        return;
    }

    strcpy(message, MSG_SUCCES_CLIENT_VALIDE);
}


/* ============================================================
   2. VERIFICATION DE L'UNICITE DE L'EMAIL
   ============================================================ */

void emailExiste(CLIENT tab[], int n, char email[], char message[])
{
    int i;

    if (message == NULL)
        return;

    message[0] = '\0';

    if (tab == NULL || email == NULL || n < 0)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    if (strlen(email) == 0)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    /* L'email doit etre unique parmi les clients actifs et inactifs */
    for (i = 0; i < n; i++)
    {
        if (strcmp(tab[i].email, email) == 0)
        {
            strcpy(message, MSG_ERREUR_EMAIL_EXISTANT);
            return;
        }
    }

    strcpy(message, MSG_SUCCES_EMAIL_DISPONIBLE);
}


/* ============================================================
   3. AJOUT D'UN CLIENT
   ============================================================ */

void ajouterClient(CLIENT tab[], int *n, int tph, CLIENT c, char message[])
{
    int i;
    int idMax = 0;

    char messageVerification[TAILLE_MESSAGE];
    char messageEmail[TAILLE_MESSAGE];

    if (message == NULL)
        return;

    message[0] = '\0';

    if (tab == NULL || n == NULL)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    if (*n < 0 || tph <= 0 || *n >= tph)
    {
        strcpy(message, MSG_ERREUR_CAPACITE);
        return;
    }

    /* Verification des informations du client */
    verifierClient(c, messageVerification);

    if (strcmp(messageVerification, MSG_SUCCES_CLIENT_VALIDE) != 0)
    {
        strcpy(message, messageVerification);
        return;
    }

    /* Verification de l'unicite de l'email */
    emailExiste(tab, *n, c.email, messageEmail);

    if (strcmp(messageEmail, MSG_SUCCES_EMAIL_DISPONIBLE) != 0)
    {
        strcpy(message, messageEmail);
        return;
    }

    /* Recherche du plus grand identifiant existant */
    for (i = 0; i < *n; i++)
    {
        if (tab[i].idClient > idMax)
            idMax = tab[i].idClient;
    }

    /* Attribution automatique de l'identifiant */
    c.idClient = idMax + 1;

    /* Initialisation des commandes */
    c.commandes = NULL;
    c.nbCommandes = 0;
    c.capaciteCommandes = 0;

    /* Initialisation de la fidelite */
    c.pointsFidelite = 0;

    /* Activation du client */
    c.actif = 1;

    /* Ajout dans le tableau */
    tab[*n] = c;
    (*n)++;

    strcpy(message, MSG_SUCCES_CLIENT_AJOUTE);
}


/* ============================================================
   4. MODIFICATION D'UN CLIENT
   ============================================================ */

void modifierClient(CLIENT tab[], int n, int idClient,
                   CLIENT nouveauClient, char message[])
{
    int i;
    int indice = -1;

    char messageVerification[TAILLE_MESSAGE];

    if (message == NULL)
        return;

    message[0] = '\0';

    if (tab == NULL || n < 0 || idClient <= 0)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    /* Recherche du client */
    for (i = 0; i < n; i++)
    {
        if (tab[i].idClient == idClient)
        {
            indice = i;
            break;
        }
    }

    if (indice == -1)
    {
        strcpy(message, MSG_ERREUR_CLIENT_INTROUVABLE);
        return;
    }

    /* Un client supprime ne peut pas etre modifie */
    if (tab[indice].actif == 0)
    {
        strcpy(message, MSG_ERREUR_CLIENT_INACTIF);
        return;
    }

    /* Verification des nouvelles informations */
    verifierClient(nouveauClient, messageVerification);

    if (strcmp(messageVerification, MSG_SUCCES_CLIENT_VALIDE) != 0)
    {
        strcpy(message, messageVerification);
        return;
    }

    /* Verification de l'unicite de l'email */
    for (i = 0; i < n; i++)
    {
        if (i != indice &&
            strcmp(tab[i].email, nouveauClient.email) == 0)
        {
            strcpy(message, MSG_ERREUR_EMAIL_EXISTANT);
            return;
        }
    }

    /* Conservation des informations non modifiables */
    nouveauClient.idClient = tab[indice].idClient;
    nouveauClient.pointsFidelite = tab[indice].pointsFidelite;
    nouveauClient.commandes = tab[indice].commandes;
    nouveauClient.nbCommandes = tab[indice].nbCommandes;
    nouveauClient.capaciteCommandes = tab[indice].capaciteCommandes;
    nouveauClient.actif = tab[indice].actif;

    /* Remplacement du client */
    tab[indice] = nouveauClient;

    strcpy(message, MSG_SUCCES_CLIENT_MODIFIE);
}


/* ============================================================
   5. SUPPRESSION LOGIQUE D'UN CLIENT
   ============================================================ */

void supprimerClient(CLIENT tab[], int n, int idClient, char message[])
{
    int i;
    int j;
    int indice = -1;

    if (message == NULL)
        return;

    message[0] = '\0';

    if (tab == NULL || n < 0 || idClient <= 0)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    /* Recherche du client */
    for (i = 0; i < n; i++)
    {
        if (tab[i].idClient == idClient)
        {
            indice = i;
            break;
        }
    }

    if (indice == -1)
    {
        strcpy(message, MSG_ERREUR_CLIENT_INTROUVABLE);
        return;
    }

    /* Verification si le client est deja supprime */
    if (tab[indice].actif == 0)
    {
        strcpy(message, MSG_ERREUR_CLIENT_SUPPRIME);
        return;
    }

    /* Verification de la structure des commandes */
    if (tab[indice].nbCommandes < 0 ||
        tab[indice].capaciteCommandes < tab[indice].nbCommandes ||
        (tab[indice].nbCommandes > 0 &&
         tab[indice].commandes == NULL))
    {
        strcpy(message, MSG_ERREUR_STRUCTURE);
        return;
    }

    /* Le client ne peut etre supprime que si toutes ses
       commandes sont annulees */
    for (j = 0; j < tab[indice].nbCommandes; j++)
    {
        if (strcmp(tab[indice].commandes[j].statut,
                   STATUT_ANNULEE) != 0)
        {
            strcpy(message, MSG_ERREUR_CLIENT_COMMANDES);
            return;
        }
    }

    /* Suppression logique */
    tab[indice].actif = 0;

    strcpy(message, MSG_SUCCES_CLIENT_SUPPRIME);
}


/* ============================================================
   6. DESTRUCTION PHYSIQUE DES DONNEES D'UN CLIENT
   ============================================================ */

void detruireClient(CLIENT *c, char message[])
{
    int i;
    int j;

    if (message == NULL)
        return;

    message[0] = '\0';

    if (c == NULL)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    /* Liberation des lignes de chaque commande */
    if (c->commandes != NULL)
    {
        for (i = 0; i < c->nbCommandes; i++)
        {
            if (c->commandes[i].lignes != NULL)
            {
                for (j = 0; j < c->commandes[i].nbLignes; j++)
                {
                    /* Les lignes sont stockees dans un tableau */
                    /* dynamique appartenant a la commande */
                }

                free(c->commandes[i].lignes);
                c->commandes[i].lignes = NULL;
            }

            c->commandes[i].nbLignes = 0;
            c->commandes[i].capaciteLignes = 0;
        }

        /* Liberation du tableau de commandes */
        free(c->commandes);
        c->commandes = NULL;
    }

    /* Reinitialisation des compteurs */
    c->nbCommandes = 0;
    c->capaciteCommandes = 0;

    strcpy(message, MSG_SUCCES_CLIENT_DETRUIT);
}


/* ============================================================
   7. RECHERCHE D'UN CLIENT
   ============================================================ */

void rechercherClient(CLIENT tab[], int n, char recherche[], char message[])
{
    int i;
    int trouve = 0;

    char idTexte[20];

    if (message == NULL)
        return;

    message[0] = '\0';

    if (tab == NULL || recherche == NULL || n < 0)
    {
        strcpy(message, MSG_ERREUR_PARAMETRES);
        return;
    }

    if (strlen(recherche) == 0)
    {
        strcpy(message, MSG_ERREUR_RECHERCHE_VIDE);
        return;
    }

    /* Recherche parmi les clients actifs */
    for (i = 0; i < n; i++)
    {
        if (tab[i].actif == 1)
        {
            sprintf(idTexte, "%d", tab[i].idClient);

            if (strcmp(idTexte, recherche) == 0 ||
                strstr(tab[i].nom, recherche) != NULL ||
                strstr(tab[i].prenom, recherche) != NULL ||
                strstr(tab[i].email, recherche) != NULL)
            {
                afficherClient(tab[i]);
                trouve = 1;
            }
        }
    }

    if (trouve)
        strcpy(message, MSG_SUCCES_CLIENT_RECHERCHE);
    else
        strcpy(message, MSG_ERREUR_CLIENT_INTROUVABLE);
}


/* ============================================================
   8. AFFICHAGE D'UN CLIENT
   ============================================================ */

void afficherClient(CLIENT c)
{
    printf("\n========== INFORMATIONS DU CLIENT ==========\n");

    printf("Identifiant : %d\n", c.idClient);
    printf("Nom        : %s\n", c.nom);
    printf("Prenom     : %s\n", c.prenom);
    printf("Email      : %s\n", c.email);
    printf("Telephone  : %s\n", c.telephone);

    printf("\nAdresse :\n");
    printf("Rue          : %s\n", c.adresse.rue);
    printf("Ville        : %s\n", c.adresse.ville);
    printf("Code postal  : %s\n", c.adresse.codePostal);
    printf("Pays         : %s\n", c.adresse.pays);

    printf("Points fidelite : %d\n", c.pointsFidelite);
    printf("Nombre de commandes : %d\n", c.nbCommandes);

    printf("Statut : %s\n",
           c.actif == 1 ? "Actif" : "Inactif");

    printf("=========================================\n");
}


/* ============================================================
   9. AFFICHAGE DE TOUS LES CLIENTS
   ============================================================ */

void afficherTousClients(CLIENT tab[], int n)
{
    int i;
    int trouve = 0;

    if (tab == NULL || n <= 0)
    {
        printf("Aucun client dans la boutique.\n");
        return;
    }

    printf("\n========== LISTE DES CLIENTS ==========\n");

    for (i = 0; i < n; i++)
    {
        if (tab[i].actif == 1)
        {
            afficherClient(tab[i]);
            trouve = 1;
        }
    }

    if (!trouve)
        printf("Aucun client actif dans la boutique.\n");

    printf("=====================================\n");
}
