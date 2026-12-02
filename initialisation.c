
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "initialisation.h"

/* Ajouter une ligne à une commande */
static void ajouterLigne(Commande *c, const Produit *p, int quantite)
{
    if (c == NULL || p == NULL ||
        quantite <= 0 || c->nbLignes >= c->capaciteLignes)
        return;

    int i = c->nbLignes;

    snprintf(c->lignes[i].refProduit,
             sizeof(c->lignes[i].refProduit), "%s", p->reference);

    snprintf(c->lignes[i].designation,
             sizeof(c->lignes[i].designation), "%s", p->designation);

    c->lignes[i].quantite = quantite;
    c->lignes[i].prixUnitaireHT = p->prixUnitaireHT;
    c->lignes[i].sousTotalHT = p->prixUnitaireHT * quantite;

    c->montantBrutHT += c->lignes[i].sousTotalHT;
    c->nbLignes++;
}

/* Calculer les montants d'une commande */
static void calculerMontants(Commande *c)
{
    if (c == NULL)
        return;

    c->tauxRemise = 0;

    if (c->montantBrutHT >= 600)
        c->tauxRemise = 15;
    else if (c->montantBrutHT >= 300)
        c->tauxRemise = 10;
    else if (c->montantBrutHT >= 100)
        c->tauxRemise = 5;

    c->montantRemise =
        c->montantBrutHT * c->tauxRemise / 100.0f;

    c->montantHT =
        c->montantBrutHT - c->montantRemise;

    c->montantTVA = c->montantHT * 0.20f;

    if (c->montantBrutHT >= 60)
        c->fraisPort = 0;
    else
        c->fraisPort = 5.90f;

    c->montantTTC =
        c->montantHT + c->montantTVA + c->fraisPort;
}

/* Ajouter une commande à un client */
static void ajouterCommande(Boutique *b, int idClient, int numero,
                            Date date, const char statut[], int nbLignes,
                            const char references[][12], int quantites[])
{
    if (b == NULL || statut == NULL || references == NULL ||
        quantites == NULL || nbLignes <= 0)
        return;

    /* Rechercher le client */
    int indice = -1;

    for (int i = 0; i < b->nbClients; i++)
    {
        if (b->clients[i].idClient == idClient)
        {
            indice = i;
            break;
        }
    }

    if (indice == -1)
        return;

    Client *client = &b->clients[indice];

    int indicesProduits[nbLignes];

    int annulee = (strcmp(statut, "ANNULEE") == 0);

    /* Vérifier tous les produits et les quantités */
    for (int i = 0; i < nbLignes; i++)
    {
        if (quantites[i] <= 0)
            return;

        indicesProduits[i] = -1;

        for (int j = 0; j < b->nbProduits; j++)
        {
            if (strcmp(references[i],
                       b->produits[j].reference) == 0)
            {
                if (!b->produits[j].actif)
                    return;

                indicesProduits[i] = j;
                break;
            }
        }

        /* Produit introuvable */
        if (indicesProduits[i] == -1)
            return;
    }

    /* Vérifier le stock, y compris les références répétées */
    if (!annulee)
    {
        for (int i = 0; i < nbLignes; i++)
        {
            int premier = 1;
            int total = 0;

            for (int j = 0; j < i; j++)
            {
                if (indicesProduits[j] == indicesProduits[i])
                    premier = 0;
            }

            if (!premier)
                continue;

            for (int j = 0; j < nbLignes; j++)
            {
                if (indicesProduits[j] == indicesProduits[i])
                    total += quantites[j];
            }

            if (b->produits[indicesProduits[i]].quantiteStock < total)
            {
                printf("Stock insuffisant pour %s.\n",
                       b->produits[indicesProduits[i]].reference);
                return;
            }
        }
    }

    /* Préparer la mémoire des lignes */
    LigneCommande *lignes =
        calloc(nbLignes, sizeof(LigneCommande));

    if (lignes == NULL)
    {
        printf("Erreur allocation lignes.\n");
        return;
    }

    /* Agrandir le tableau des commandes */
    Commande *temp = realloc(
        client->commandes,
        (client->nbCommandes + 1) * sizeof(Commande)
    );

    if (temp == NULL)
    {
        printf("Erreur allocation commande.\n");
        free(lignes);
        return;
    }

    client->commandes = temp;

    Commande *c = &client->commandes[client->nbCommandes];

    /* Initialiser la commande */
    c->numero = numero;
    c->idClient = idClient;
    c->dateCommande = date;

    snprintf(c->statut, sizeof(c->statut), "%s", statut);

    c->nbLignes = 0;
    c->capaciteLignes = nbLignes;
    c->lignes = lignes;
    c->montantBrutHT = 0;

    c->adresseLivraison = client->adresse;

    /* Ajouter les produits */
    for (int i = 0; i < nbLignes; i++)
    {
        ajouterLigne(c,
                     &b->produits[indicesProduits[i]],
                     quantites[i]);
    }

    /* Calculer les montants */
    calculerMontants(c);

    /* Déduire le stock et attribuer les points */
    if (!annulee)
    {
        for (int i = 0; i < nbLignes; i++)
        {
            b->produits[indicesProduits[i]].quantiteStock
                -= quantites[i];
        }

        client->pointsFidelite += (int)(c->montantTTC / 10);
    }

    client->nbCommandes++;
}

/* Initialiser toutes les données de démonstration */
void initialiserDonneesTest(Boutique *b)
{
    if (b == NULL)
        return;

    snprintf(b->nom, sizeof(b->nom), "%s", "ShopFlow");

    b->nbProduits = 0;
    b->nbClients = 0;

    b->produits = NULL;
    b->clients = NULL;

    b->numeroSuivant = 1007;
    b->idClientSuivant = 6;

    /* 1. Création des produits */
    b->capaciteProduits = 8;

    b->produits = malloc(8 * sizeof(Produit));

    if (b->produits == NULL)
    {
        printf("Erreur allocation produits.\n");
        exit(EXIT_FAILURE);
    }

    Produit produits[] =
    {
        {"PRD-0001", "Clavier mecanique", "Informatique", 79.90f, 42, 10, 1},
        {"PRD-0002", "Souris sans fil", "Informatique", 24.50f, 8, 15, 1},
        {"PRD-0003", "Ecran 27 pouces", "Informatique", 199.00f, 6, 5, 1},
        {"PRD-0004", "Casque audio", "Audio", 89.90f, 25, 10, 1},
        {"PRD-0005", "Enceinte Bluetooth", "Audio", 59.90f, 12, 8, 1},
        {"PRD-0006", "Cable HDMI 2m", "Accessoires", 9.90f, 120, 30, 1},
        {"PRD-0007", "Hub USB-C", "Accessoires", 49.90f, 4, 10, 1},
        {"PRD-0008", "Disque SSD 1To", "Stockage", 109.00f, 18, 6, 1}
    };

    for (int i = 0; i < 8; i++)
    {
        b->produits[i] = produits[i];
        b->nbProduits++;
    }

    /* 2. Création des clients */
    b->capaciteClients = 5;

    b->clients = malloc(5 * sizeof(Client));

    if (b->clients == NULL)
    {
        printf("Erreur allocation clients.\n");
        detruireBoutique(b);
        exit(EXIT_FAILURE);
    }

    Client clients[] =
    {
        {1, "Dupont", "Lucas", "lucas@mail.fr", "0611111111",
         {"12 rue de Paris", "Evry", "91000", "France"},
         0, 0, 0, NULL, 1},

        {2, "Martin", "Emma", "emma@mail.fr", "0622222222",
         {"5 avenue Victor Hugo", "Massy", "91300", "France"},
         0, 0, 0, NULL, 1},

        {3, "Bernard", "Julie", "julie@mail.fr", "0633333333",
         {"8 rue des Lilas", "Athis-Mons", "91200", "France"},
         0, 0, 0, NULL, 1},

        {4, "Petit", "Hugo", "hugo@mail.fr", "0644444444",
         {"20 rue Pasteur", "Juvisy", "91260", "France"},
         0, 0, 0, NULL, 1},

        {5, "Robert", "Sarah", "sarah@mail.fr", "0655555555",
         {"3 boulevard de la Gare", "Paray-Vieille-Poste", "91550", "France"},
         0, 0, 0, NULL, 1}
    };

    for (int i = 0; i < 5; i++)
    {
        b->clients[i] = clients[i];
        b->clients[i].nbCommandes = 0;
        b->clients[i].capaciteCommandes = 0;
        b->clients[i].commandes = NULL;

        b->nbClients++;
    }

    /* 3. Création des commandes */

    char refs1[][12] = {"PRD-0001", "PRD-0002", "PRD-0004"};
    int qtes1[] = {2, 1, 1};
    Date d1 = {12, 3, 2026};

    ajouterCommande(b, 1, 1001, d1, "LIVREE", 3, refs1, qtes1);

    char refs2[][12] = {"PRD-0003", "PRD-0008"};
    int qtes2[] = {1, 1};
    Date d2 = {14, 3, 2026};

    ajouterCommande(b, 2, 1002, d2, "EN_COURS", 2, refs2, qtes2);

    char refs3[][12] = {"PRD-0004", "PRD-0005", "PRD-0006"};
    int qtes3[] = {1, 2, 3};
    Date d3 = {15, 3, 2026};

    ajouterCommande(b, 3, 1003, d3, "EXPEDIEE", 3, refs3, qtes3);

    char refs4[][12] = {"PRD-0002", "PRD-0006"};
    int qtes4[] = {1, 2};
    Date d4 = {17, 3, 2026};

    ajouterCommande(b, 4, 1004, d4, "ANNULEE", 2, refs4, qtes4);

    char refs5[][12] = {"PRD-0001", "PRD-0003", "PRD-0008"};
    int qtes5[] = {3, 2, 2};
    Date d5 = {18, 3, 2026};

    ajouterCommande(b, 5, 1005, d5, "LIVREE", 3, refs5, qtes5);

    char refs6[][12] = {"PRD-0001", "PRD-0003", "PRD-0008"};
    int qtes6[] = {2, 2, 2};
    Date d6 = {20, 3, 2026};

    ajouterCommande(b, 1, 1006, d6, "EN_COURS", 3, refs6, qtes6);
}

/* Libérer toute la mémoire */
void detruireBoutique(Boutique *b)
{
    if (b == NULL)
        return;

    for (int i = 0; i < b->nbClients; i++)
    {
        for (int j = 0; j < b->clients[i].nbCommandes; j++)
        {
            free(b->clients[i].commandes[j].lignes);
        }

        free(b->clients[i].commandes);
    }

    free(b->clients);
    free(b->produits);

    b->clients = NULL;
    b->produits = NULL;

    b->nbClients = 0;
    b->nbProduits = 0;

    b->capaciteClients = 0;
    b->capaciteProduits = 0;

    b->numeroSuivant = 0;
    b->idClientSuivant = 0;
}
