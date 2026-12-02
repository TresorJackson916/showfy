#include <stdio.h>
#include <string.h>
#include "statistique.h"
#include "commande.h"
#include "client.h"
#include "produit.h"

/* Calcul du chiffre d'affaires TTC */
float ChiffreAffaires(Boutique *b)
{
    float total = 0;

    for (int i = 0; i < b->nbClients; i++)
    {
        for (int j = 0; j < b->clients[i].nbCommandes; j++)
        {
            Commande *c = &b->clients[i].commandes[j];

            if (strcmp(c->statut, "ANNULEE") != 0)
            {
                total += c->montantTTC;
            }
        }
    }

    return total;
}

/* Nombre de commandes contenant un produit */
int nombreCommandes(Boutique *b, char reference[])
{
    int compteur = 0;

    for (int i = 0; i < b->nbClients; i++)
    {
        for (int j = 0; j < b->clients[i].nbCommandes; j++)
        {
            Commande *c = &b->clients[i].commandes[j];

            if (strcmp(c->statut, "ANNULEE") != 0)
            {
                for (int k = 0; k < c->nbLignes; k++)
                {
                    if (strcmp(c->lignes[k].refProduit, reference) == 0)
                    {
                        compteur++;
                        break;
                    }
                }
            }
        }
    }

    return compteur;
}

void PalmaresProduits(const Boutique *b)
{
    if (b == NULL || b->nbProduits == 0)
    {
        printf("Aucun produit disponible.\n");
        return;
    }

    int quantites[b->nbProduits];
    int indices[b->nbProduits];

    /* Initialisation */
    for (int i = 0; i < b->nbProduits; i++)
    {
        quantites[i] = 0;
        indices[i] = i;
    }

    /* Calcul des quantites vendues */
    for (int i = 0; i < b->nbClients; i++)
    {
        const Client *cl = &b->clients[i];

        if (!cl->actif)
            continue;

        for (int j = 0; j < cl->nbCommandes; j++)
        {
            const Commande *c = &cl->commandes[j];

            if (strcmp(c->statut, "ANNULEE") == 0)
                continue;

            for (int k = 0; k < c->nbLignes; k++)
            {
                for (int p = 0; p < b->nbProduits; p++)
                {
                    if (b->produits[p].actif &&
                        strcmp(c->lignes[k].refProduit,
                               b->produits[p].reference) == 0)
                    {
                        quantites[p] += c->lignes[k].quantite;
                        break;
                    }
                }
            }
        }
    }

    /* Classement decroissant */
    for (int i = 0; i < b->nbProduits - 1; i++)
    {
        for (int j = i + 1; j < b->nbProduits; j++)
        {
            if (quantites[indices[j]] > quantites[indices[i]])
            {
                int temp = indices[i];
                indices[i] = indices[j];
                indices[j] = temp;
            }
        }
    }

    printf("\n===== TOP 5 DES PRODUITS LES PLUS VENDUS =====\n");

    int affiches = 0;

    for (int i = 0; i < b->nbProduits && affiches < 5; i++)
    {
        int p = indices[i];

        if (!b->produits[p].actif)
            continue;

        printf("%d. %s | Quantite vendue : %d\n",
               affiches + 1,
               b->produits[p].designation,
               quantites[p]);

        affiches++;
    }
}

/* Classement des clients selon leur chiffre d'affaires */
void palmaresClients(Boutique *b)
{
    float totaux[b->nbClients];

    printf("\n===== CLASSEMENT DES CLIENTS =====\n");

    for (int i = 0; i < b->nbClients; i++)
    {
        totaux[i] = 0;

        for (int j = 0; j < b->clients[i].nbCommandes; j++)
        {
            Commande *c = &b->clients[i].commandes[j];

            if (strcmp(c->statut, "ANNULEE") != 0)
            {
                totaux[i] += c->montantTTC;
            }
        }
    }

    /* Tri du plus grand chiffre d'affaires au plus petit */
    for (int i = 0; i < b->nbClients - 1; i++)
    {
        for (int j = i + 1; j < b->nbClients; j++)
        {
            if (totaux[j] > totaux[i])
            {
                float temp = totaux[i];
                totaux[i] = totaux[j];
                totaux[j] = temp;

                Client tempClient = b->clients[i];
                b->clients[i] = b->clients[j];
                b->clients[j] = tempClient;
            }
        }
    }

    for (int i = 0; i < b->nbClients; i++)
    {
        printf("%d. %s %s : %.2f euros\n",
               i + 1,
               b->clients[i].prenom,
               b->clients[i].nom,
               totaux[i]);
    }
}

/* Affichage des statistiques générales */
void afficherStatistiques(Boutique *b)
{
    float totalHT = 0;
    float totalTTC = 0;
    int totalCommandes = 0;

    for (int i = 0; i < b->nbClients; i++)
    {
        for (int j = 0; j < b->clients[i].nbCommandes; j++)
        {
            Commande *c = &b->clients[i].commandes[j];

            if (strcmp(c->statut, "ANNULEE") != 0)
            {
                totalHT += c->montantHT;
                totalTTC += c->montantTTC;
                totalCommandes++;
            }
        }
    }

    printf("\n===== STATISTIQUES SHOPFLOW =====\n");
    printf("Nombre de produits : %d\n", b->nbProduits);
    printf("Nombre de clients : %d\n", b->nbClients);
    printf("Nombre de commandes valides : %d\n", totalCommandes);
    printf("Chiffre d'affaires HT : %.2f euros\n", totalHT);
    printf("Chiffre d'affaires TTC : %.2f euros\n", totalTTC);

    printf("\n===== ALERTES DE STOCK =====\n");

    for (int i = 0; i < b->nbProduits; i++)
    {
        if (b->produits[i].actif == 1 &&
            b->produits[i].quantiteStock <= b->produits[i].seuilAlerte)
        {
            printf("%s : stock de %d\n",
                   b->produits[i].designation,
                   b->produits[i].quantiteStock);
        }
    }

    palmaresClients(b);
}

/* Statistiques par catégorie */
void StatistiquesCategories(Boutique *b)
{
    printf("\n===== STATISTIQUES PAR CATEGORIE =====\n");

    for (int i = 0; i < b->nbProduits; i++)
    {
        int dejaAffichee = 0;

        for (int j = 0; j < i; j++)
        {
            if (strcmp(b->produits[i].categorie,
                       b->produits[j].categorie) == 0)
            {
                dejaAffichee = 1;
                break;
            }
        }

        if (dejaAffichee == 0)
        {
            int nombre = 0;

            for (int j = 0; j < b->nbProduits; j++)
            {
                if (strcmp(b->produits[i].categorie,
                           b->produits[j].categorie) == 0)
                {
                    nombre++;
                }
            }

            printf("%s : %d produits\n",
                   b->produits[i].categorie,
                   nombre);
        }
    }
}