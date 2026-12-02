#include <stdio.h>
#include "type.h"
#include "utils.h"
#include "produit.h"
#include "client.h"
#include "commande.h"
#include "statistique.h"

/* MENU GESTION DES PRODUITS */
void menuProduits(Boutique *b)
{
    int choix;

    do {
        effacerEcran();

        printf("\n===== GESTION DES PRODUITS =====\n");
        printf("1. Ajouter un produit\n");
        printf("2. Modifier un produit\n");
        printf("3. Supprimer un produit\n");
        printf("4. Afficher les produits\n");
        printf("5. Rechercher un produit\n");
        printf("0. Retour\n");

        choix = saisirEntier("Votre choix : ");

        switch (choix) {
            case 1: ajouterProduit(b); break;
            case 2: modifierProduit(b); break;
            case 3: supprimerProduit(b); break;
            case 4: afficherProduits(b); break;
            case 5: rechercherProduit(b); break;
            case 0: break;
            default: printf("Choix invalide.\n");
        }

        if (choix != 0) {
            printf("\nAppuyez sur Entree...");
            getchar();
        }

    } while (choix != 0);
}

/* MENU GESTION DES CLIENTS */
void menuClients(Boutique *b)
{
    int choix;

    do {
        effacerEcran();

        printf("\n===== GESTION DES CLIENTS =====\n");
        printf("1. Ajouter un client\n");
        printf("2. Modifier un client\n");
        printf("3. Supprimer un client\n");
        printf("4. Afficher les clients\n");
        printf("5. Afficher un client\n");
        printf("0. Retour\n");

        choix = saisirEntier("Votre choix : ");

        switch (choix) {
            case 1: ajouterClient(b); break;
            case 2: modifierClient(b); break;
            case 3: supprimerClient(b); break;
            case 4: afficherClients(b); break;
            case 5: afficherClient(b); break;
            case 0: break;
            default: printf("Choix invalide.\n");
        }

        if (choix != 0) {
            printf("\nAppuyez sur Entree...");
            getchar();
        }

    } while (choix != 0);
}

/* MENU GESTION DES COMMANDES */
void menuCommandes(Boutique *b)
{
    int choix;

    do {
        effacerEcran();

        printf("\n===== GESTION DES COMMANDES =====\n");
        printf("1. Creer une commande\n");
        printf("2. Ajouter une ligne\n");
        printf("3. Supprimer une ligne\n");
        printf("4. Modifier le statut\n");
        printf("5. Annuler une commande\n");
        printf("6. Afficher les commandes\n");
        printf("7. Afficher une commande\n");
        printf("0. Retour\n");

        choix = saisirEntier("Votre choix : ");

        switch (choix) {
            case 1: ajouterCommande(b); break;
            case 2: ajouterLigne(b); break;
            case 3: supprimerLigne(b); break;
            case 4: modifierStatut(b); break;
            case 5: annulerCommande(b); break;
            case 6: afficherCommandes(b); break;
            case 7: afficherCommande(b); break;
            case 0: break;
            default: printf("Choix invalide.\n");
        }

        if (choix != 0) {
            printf("\nAppuyez sur Entree...");
            getchar();
        }

    } while (choix != 0);
}

/* MENU STATISTIQUES */
void menuStatistiques(Boutique *b)
{
    int choix;

    do {
        effacerEcran();

        printf("\n===== STATISTIQUES SHOPFLOW =====\n");
        printf("1. Chiffre d'affaires TTC\n");
        printf("2. Statistiques generales\n");
        printf("3. Statistiques par categorie\n");
        printf("4. Palmares des clients\n");
        printf("0. Retour\n");

        choix = saisirEntier("Votre choix : ");

        switch (choix) {
            case 1:
                printf("Chiffre d'affaires : %.2f EUR\n",
                       ChiffreAffaires(b));
                break;
            case 2:
                afficherStatistiques(b);
                break;
            case 3:
                StatistiquesCategories(b);
                break;
            case 4:
                palmaresClients(b);
                break;
            case 0: break;
            default: printf("Choix invalide.\n");
        }

        if (choix != 0) {
            printf("\nAppuyez sur Entree...");
            getchar();
        }

    } while (choix != 0);
}