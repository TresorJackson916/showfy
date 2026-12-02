/* ==========================================================================
 * menu.c - Squelette de demarrage pour tester le projet (XTI101)
 * --------------------------------------------------------------------------
 * BUT : un programme qui COMPIL ET TOURNE en 1 commande, des le premier jour.
 *
 *
 * CONTENU : navigation complete (4 sous-menus) + bouchons [STUB] pour
 * chaque fonctionnalite. Vous devez changer les stubs,
 * un par un, par leurs vraies fonctions ecrites dans leurs modules :
 *
 * Le cycle de travail (à répéter pour chaque fonctionnalité)
 * Copy1. CHOISIR une fonctionnalité du menu           (ex. « ajouter un produit »)
 * 2. ÉCRIRE la fonction dans son module           (produit.c)
 * 3. DÉCLARER le prototype dans son header        (produit.h)
 * 4. INCLURE le header dans menu_rapide.c         (#include "produit.h")
 * 5. SUPPRIMER le stub correspondant              (la ligne [STUB] ajouterProduit)
 * 6. RECOMPILER et tester
 *
 * ========================================================================== */


#include <stdio.h>
#include <stdlib.h>

#include "type.h"
#include "initialisation.h"
#include "utils.h"
#include "produit.h"
#include "client.h"
#include "commande.h"
#include "statistique.h"

/* MENU PRINCIPAL */
int main(void)
{
    Boutique boutique = {0};
    int choix;

    initialiserDonneesTest(&boutique);

    do {
        printf("\n====================================\n");
        printf("          SHOPFLOW - ACCUEIL        \n");
        printf("====================================\n");

        printf("\n1. Gestion des produits\n");
        printf("2. Gestion des clients\n");
        printf("3. Gestion des commandes\n");
        printf("4. Statistiques\n");
        printf("0. Quitter\n");

        choix = saisirEntier("\nVotre choix : ");

        switch (choix)
        {
            /* GESTION DES PRODUITS */
            case 1:
            {
                int choixProduit;

                do {
                    printf("\n===== GESTION DES PRODUITS =====\n");
                    printf("1. Ajouter un produit\n");
                    printf("2. Modifier un produit\n");
                    printf("3. Supprimer un produit\n");
                    printf("4. Afficher les produits\n");
                    printf("5. Rechercher un produit\n");
                    printf("0. Retour\n");

                    choixProduit = saisirEntier("Votre choix : ");

                    switch (choixProduit)
                    {
                        case 1: ajouterProduit(&boutique); break;
                        case 2: modifierProduit(&boutique); break;
                        case 3: supprimerProduit(&boutique); break;
                        case 4: afficherProduits(&boutique); break;
                        case 5: rechercherProduit(&boutique); break;
                        case 0: break;
                        default: printf("Choix invalide.\n");
                    }

                } while (choixProduit != 0);

                break;
            }

            /* GESTION DES CLIENTS */
            case 2:
            {
                int choixClient;

                do {
                    printf("\n===== GESTION DES CLIENTS =====\n");
                    printf("1. Ajouter un client\n");
                    printf("2. Modifier un client\n");
                    printf("3. Supprimer un client\n");
                    printf("4. Afficher les clients\n");
                    printf("5. Afficher un client\n");
                    printf("0. Retour\n");

                    choixClient = saisirEntier("Votre choix : ");

                    switch (choixClient)
                    {
                        case 1: ajouterClient(&boutique); break;
                        case 2: modifierClient(&boutique); break;
                        case 3: supprimerClient(&boutique); break;
                        case 4: afficherClients(&boutique); break;
                        case 5: afficherClient(&boutique); break;
                        case 0: break;
                        default: printf("Choix invalide.\n");
                    }

                } while (choixClient != 0);

                break;
            }

            /* GESTION DES COMMANDES */
            case 3:
            {
                int choixCommande;

                do {
                    printf("\n===== GESTION DES COMMANDES =====\n");
                    printf("1. Creer une commande\n");
                    printf("2. Ajouter une ligne\n");
                    printf("3. Supprimer une ligne\n");
                    printf("4. Modifier le statut\n");
                    printf("5. Annuler une commande\n");
                    printf("6. Afficher les commandes\n");
                    printf("7. Afficher une commande\n");
                    printf("0. Retour\n");

                    choixCommande = saisirEntier("Votre choix : ");

                    switch (choixCommande)
                    {
                        case 1: ajouterCommande(&boutique); break;
                        case 2: ajouterLigne(&boutique); break;
                        case 3: supprimerLigne(&boutique); break;
                        case 4: modifierStatut(&boutique); break;
                        case 5: annulerCommande(&boutique); break;
                        case 6: afficherCommandes(&boutique); break;
                        case 7: afficherCommande(&boutique); break;
                        case 0: break;
                        default: printf("Choix invalide.\n");
                    }

                } while (choixCommande != 0);

                break;
            }

            /* STATISTIQUES */
            case 4:
            {
                int choixStat;

                do {
                    printf("\n===== STATISTIQUES SHOPFLOW =====\n");
                    printf("1. Chiffre d'affaires TTC\n");
                    printf("2. Statistiques generales\n");
                    printf("3. Statistiques par categorie\n");
                    printf("4. Palmares des clients\n");
                    printf("5. Palmares des produits\n");
                    printf("0. Retour\n");

                    choixStat = saisirEntier("Votre choix : ");

                    switch (choixStat)
                    {
                        case 1:
                            printf("Chiffre d'affaires : %.2f EUR\n",
                                   ChiffreAffaires(&boutique));
                            break;

                        case 2:
                            afficherStatistiques(&boutique);
                            break;

                        case 3:
                            StatistiquesCategories(&boutique);
                            break;

                        case 4:
                            palmaresClients(&boutique);
                            break;
                            case 5:
                            PalmaresProduits(&boutique);

                        case 0: break;
                        default: printf("Choix invalide.\n");
                    }

                } while (choixStat != 0);

                break;
            }

            case 0:
                printf("\nFermeture de ShopFlow...\n");
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 0);

    detruireBoutique(&boutique);

    return EXIT_SUCCESS;
}

