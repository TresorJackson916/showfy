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
#include <string.h>


#include "boutique.h"
#include "type.h"
#include "client.h"
#include "commande.h"
#include "produit.h"


/* ============================================================
   1. FONCTIONS DE SAISIE
   ============================================================ */

/* Saisie d'un entier */

static int lireEntier(void)
{
    int valeur;

    while (scanf("%d", &valeur) != 1)
    {
        printf("Saisie invalide. Recommencez : ");

        while (getchar() != '\n');

    }

    while (getchar() != '\n');

    return valeur;
}


/* Saisie d'un reel */

static float lireReel(void)
{
    float valeur;

    while (scanf("%f", &valeur) != 1)
    {
        printf("Saisie invalide. Recommencez : ");

        while (getchar() != '\n');
    }

    while (getchar() != '\n');

    return valeur;
}


/* Saisie d'une chaine */

static void lireChaine(char chaine[], int taille)
{
    if (fgets(chaine, taille, stdin) != NULL)
    {
        chaine[strcspn(chaine, "\n")] = '\0';
    }
}


/* Lecture du choix dans un menu */

static int lireChoix(void)
{
    int choix;

    printf("Votre choix : ");
    choix = lireEntier();

    return choix;
}


/* Affichage du message retourne par une fonction */

static void afficherMessage(char message[])
{
    printf("\n%s\n", message);
}


/* ============================================================
   2. GESTION DES PRODUITS
   ============================================================ */

/* Ajouter un produit */

static void ajouterProduitMenu(BOUTIQUE *b)
{
    PRODUIT p;
    char message[TAILLE_MESSAGE];

    printf("\n===== AJOUT D'UN PRODUIT =====\n");

    printf("Reference : ");
    lireChaine(p.reference, TAILLE_REFERENCE);

    printf("Designation : ");
    lireChaine(p.designation, TAILLE_DESIGNATION);

    printf("Categorie : ");
    lireChaine(p.categorie, TAILLE_CATEGORIES);

    printf("Prix unitaire HT : ");
    p.prixUnitaireHT = lireReel();

    printf("Quantite en stock : ");
    p.quantiteStock = lireEntier();

    printf("Seuil d'alerte : ");
    p.seuilAlerte = lireEntier();

    p.actif = 1;

    boutiqueAjouterProduit(b, p, message);

    afficherMessage(message);
}


/* Modifier un produit */

static void modifierProduitMenu(BOUTIQUE *b)
{
    PRODUIT p;
    char reference[TAILLE_REFERENCE];
    char message[TAILLE_MESSAGE];

    printf("\n===== MODIFICATION D'UN PRODUIT =====\n");

    printf("Reference du produit a modifier : ");
    lireChaine(reference, TAILLE_REFERENCE);

    printf("Nouvelle designation : ");
    lireChaine(p.designation, TAILLE_DESIGNATION);

    printf("Nouvelle categorie : ");
    lireChaine(p.categorie, TAILLE_CATEGORIES);

    printf("Nouveau prix unitaire HT : ");
    p.prixUnitaireHT = lireReel();

    printf("Nouvelle quantite en stock : ");
    p.quantiteStock = lireEntier();

    printf("Nouveau seuil d'alerte : ");
    p.seuilAlerte = lireEntier();

    p.actif = 1;

    boutiqueModifierProduit(
        b,
        reference,
        p,
        message);

    afficherMessage(message);
}


/* Supprimer un produit */

static void supprimerProduitMenu(BOUTIQUE *b)
{
    char reference[TAILLE_REFERENCE];
    char message[TAILLE_MESSAGE];

    printf("\n===== SUPPRESSION D'UN PRODUIT =====\n");

    printf("Reference du produit a supprimer : ");
    lireChaine(reference, TAILLE_REFERENCE);

    boutiqueSupprimerProduit(
        b,
        reference,
        message);

    afficherMessage(message);
}


/* Afficher le catalogue */

static void afficherCatalogueMenu(BOUTIQUE *b)
{
    printf("\n===== CATALOGUE DES PRODUITS =====\n");

    afficherTousProduits(
        b->produits,
        b->nbProduits);
}


/* Sous-menu produits */

static void menuProduits(BOUTIQUE *b)
{
    int choix;

    do
    {
        printf("\n===== GESTION DES PRODUITS =====\n");
        printf("1. Ajouter un produit\n");
        printf("2. Modifier un produit\n");
        printf("3. Supprimer un produit\n");
        printf("4. Afficher le catalogue\n");
        printf("0. Retour au menu principal\n");

        choix = lireChoix();

        switch (choix)
        {
            case 1:
                ajouterProduitMenu(b);
                break;

            case 2:
                modifierProduitMenu(b);
                break;

            case 3:
                supprimerProduitMenu(b);
                break;

            case 4:
                afficherCatalogueMenu(b);
                break;

            case 0:
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 0);
}


/* ============================================================
   3. GESTION DES CLIENTS
   ============================================================ */

/* Ajouter un client */

static void ajouterClientMenu(BOUTIQUE *b)
{
    CLIENT c;
    char message[TAILLE_MESSAGE];

    printf("\n===== AJOUT D'UN CLIENT =====\n");

    printf("Nom : ");
    lireChaine(c.nom, TAILLE_NOM);

    printf("Prenom : ");
    lireChaine(c.prenom, TAILLE_PRENOM);

    printf("Email : ");
    lireChaine(c.email, TAILLE_EMAIL);

    printf("Telephone : ");
    lireChaine(c.telephone, TAILLE_TELEPHONE);

    printf("Rue : ");
    lireChaine(c.adresse.rue, TAILLE_RUE);

    printf("Ville : ");
    lireChaine(c.adresse.ville, TAILLE_VILLE);

    printf("Code postal : ");
    lireChaine(c.adresse.codePostal, TAILLE_CODE_POSTAL);

    printf("Pays : ");
    lireChaine(c.adresse.pays, TAILLE_PAYS);

    c.pointsFidelite = 0;
    c.nbCommandes = 0;
    c.capaciteCommandes = 0;
    c.commandes = NULL;
    c.actif = 1;

    boutiqueAjouterClient(b, c, message);

    afficherMessage(message);
}


/* Modifier un client */

static void modifierClientMenu(BOUTIQUE *b)
{
    CLIENT c;
    int idClient;
    char message[TAILLE_MESSAGE];

    printf("\n===== MODIFICATION D'UN CLIENT =====\n");

    printf("Identifiant du client : ");
    idClient = lireEntier();

    printf("Nouveau nom : ");
    lireChaine(c.nom, TAILLE_NOM);

    printf("Nouveau prenom : ");
    lireChaine(c.prenom, TAILLE_PRENOM);

    printf("Nouvel email : ");
    lireChaine(c.email, TAILLE_EMAIL);

    printf("Nouveau telephone : ");
    lireChaine(c.telephone, TAILLE_TELEPHONE);

    printf("Nouvelle rue : ");
    lireChaine(c.adresse.rue, TAILLE_RUE);

    printf("Nouvelle ville : ");
    lireChaine(c.adresse.ville, TAILLE_VILLE);

    printf("Nouveau code postal : ");
    lireChaine(c.adresse.codePostal, TAILLE_CODE_POSTAL);

    printf("Nouveau pays : ");
    lireChaine(c.adresse.pays, TAILLE_PAYS);

    c.actif = 1;

    boutiqueModifierClient(
        b,
        idClient,
        c,
        message);

    afficherMessage(message);
}


/* Supprimer un client */

static void supprimerClientMenu(BOUTIQUE *b)
{
    int idClient;
    char message[TAILLE_MESSAGE];

    printf("\n===== SUPPRESSION D'UN CLIENT =====\n");

    printf("Identifiant du client : ");
    idClient = lireEntier();

    boutiqueSupprimerClient(
        b,
        idClient,
        message);

    afficherMessage(message);
}


/* Afficher la liste des clients */

static void afficherListeClientsMenu(BOUTIQUE *b)
{
    printf("\n===== LISTE DES CLIENTS =====\n");

    afficherTousClients(
        b->clients,
        b->nbClients);
}


/* Sous-menu clients */

static void menuClients(BOUTIQUE *b)
{
    int choix;

    do
    {
        printf("\n===== GESTION DES CLIENTS =====\n");
        printf("1. Ajouter un client\n");
        printf("2. Modifier un client\n");
        printf("3. Supprimer un client\n");
        printf("4. Afficher la liste des clients\n");
        printf("0. Retour au menu principal\n");

        choix = lireChoix();

        switch (choix)
        {
            case 1:
                ajouterClientMenu(b);
                break;

            case 2:
                modifierClientMenu(b);
                break;

            case 3:
                supprimerClientMenu(b);
                break;

            case 4:
                afficherListeClientsMenu(b);
                break;

            case 0:
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 0);
}


/* ============================================================
   4. GESTION DES COMMANDES
   ============================================================ */

/* Creer une commande */

static void creerCommandeMenu(BOUTIQUE *b)
{
    int idClient;
    int jour, mois, annee;
    int choix;
    float tauxRemise;
    float fraisPort;

    ADRESSE adresseLivraison;

    char message[TAILLE_MESSAGE];

    printf("\n===== CREATION D'UNE COMMANDE =====\n");

    printf("Identifiant du client : ");
    idClient = lireEntier();

    printf("\nDate de commande\n");

    printf("Jour : ");
    jour = lireEntier();

    printf("Mois : ");
    mois = lireEntier();

    printf("Annee : ");
    annee = lireEntier();

    printf("\nTaux de remise\n");
    printf("0. 0 %%\n");
    printf("1. 5 %%\n");
    printf("2. 10 %%\n");
    printf("3. 15 %%\n");

    choix = lireChoix();

    switch (choix)
    {
        case 0:
            tauxRemise = 0.0f;
            break;

        case 1:
            tauxRemise = 0.05f;
            break;

        case 2:
            tauxRemise = 0.10f;
            break;

        case 3:
            tauxRemise = 0.15f;
            break;

        default:
            printf("Choix invalide. Remise de 0 %% appliquee.\n");
            tauxRemise = 0.0f;
    }

    printf("\nFrais de livraison\n");
    printf("0. Livraison gratuite\n");
    printf("1. Livraison a 5.90 euros\n");

    choix = lireChoix();

    if (choix == 1)
        fraisPort = 5.90f;
    else
        fraisPort = 0.0f;

    printf("\n===== ADRESSE DE LIVRAISON =====\n");

    printf("Rue : ");
    lireChaine(adresseLivraison.rue, TAILLE_RUE);

    printf("Ville : ");
    lireChaine(adresseLivraison.ville, TAILLE_VILLE);

    printf("Code postal : ");
    lireChaine(adresseLivraison.codePostal, TAILLE_CODE_POSTAL);

    printf("Pays : ");
    lireChaine(adresseLivraison.pays, TAILLE_PAYS);

    DATE dateCommande;

    dateCommande.jour = jour;
    dateCommande.mois = mois;
    dateCommande.annee = annee;

    boutiqueAjouterCommande(
        b,
        idClient,
        dateCommande,
        tauxRemise,
        fraisPort,
        adresseLivraison,
        message);

    afficherMessage(message);

    if (strcmp(message, MSG_COMMANDE_AJOUTEE) == 0)
    {
        printf("\nCommande creee. Vous pouvez maintenant");
        printf(" ajouter ses lignes depuis le menu.\n");
    }
}


/* Ajouter une ligne a une commande */

static void ajouterLigneMenu(BOUTIQUE *b)
{
    int idClient;
    int numero;
    int quantite;

    char reference[TAILLE_REFERENCE];
    char message[TAILLE_MESSAGE];

    printf("\n===== AJOUT D'UNE LIGNE DE COMMANDE =====\n");

    printf("Identifiant du client : ");
    idClient = lireEntier();

    printf("Numero de commande : ");
    numero = lireEntier();

    printf("Reference du produit : ");
    lireChaine(reference, TAILLE_REFERENCE);

    printf("Quantite : ");
    quantite = lireEntier();

    boutiqueAjouterLigneCommande(
        b,
        idClient,
        numero,
        reference,
        quantite,
        message);

    afficherMessage(message);
}


/* Supprimer une ligne de commande */

static void supprimerLigneMenu(BOUTIQUE *b)
{
    int idClient;
    int numero;

    char reference[TAILLE_REFERENCE];
    char message[TAILLE_MESSAGE];

    printf("\n===== SUPPRESSION D'UNE LIGNE =====\n");

    printf("Identifiant du client : ");
    idClient = lireEntier();

    printf("Numero de commande : ");
    numero = lireEntier();

    printf("Reference du produit : ");
    lireChaine(reference, TAILLE_REFERENCE);

    boutiqueSupprimerLigneCommande(
        b,
        idClient,
        numero,
        reference,
        message);

    afficherMessage(message);
}


/* Modifier le statut d'une commande */

static void modifierStatutMenu(BOUTIQUE *b)
{
    int idClient;
    int numero;
    int choix;

    char nouveauStatut[TAILLE_STATUT];
    char message[TAILLE_MESSAGE];

    printf("\n===== MODIFICATION DU STATUT =====\n");

    printf("Identifiant du client : ");
    idClient = lireEntier();

    printf("Numero de commande : ");
    numero = lireEntier();

    printf("\nNouveau statut :\n");
    printf("1. EXPEDIEE\n");
    printf("2. LIVREE\n");

    choix = lireChoix();

    switch (choix)
    {
        case 1:
            strcpy(nouveauStatut, STATUT_EXPEDIEE);
            break;

        case 2:
            strcpy(nouveauStatut, STATUT_LIVREE);
            break;

        default:
            printf("Choix invalide.\n");
            return;
    }

    boutiqueModifierStatutCommande(
        b,
        idClient,
        numero,
        nouveauStatut,
        message);

    afficherMessage(message);
}


/* Annuler une commande */

static void annulerCommandeMenu(BOUTIQUE *b)
{
    int idClient;
    int numero;

    char message[TAILLE_MESSAGE];

    printf("\n===== ANNULATION D'UNE COMMANDE =====\n");

    printf("Identifiant du client : ");
    idClient = lireEntier();

    printf("Numero de commande : ");
    numero = lireEntier();

    boutiqueAnnulerCommande(
        b,
        idClient,
        numero,
        message);

    afficherMessage(message);
}


/* Afficher toutes les commandes */

static void afficherToutesCommandesMenu(BOUTIQUE *b)
{
    printf("\n===== LISTE DES COMMANDES =====\n");

    afficherToutesCommandes(
        b->clients,
        b->nbClients);
}


/* Sous-menu commandes */

static void menuCommandes(BOUTIQUE *b)
{
    int choix;

    do
    {
        printf("\n===== GESTION DES COMMANDES =====\n");
        printf("1. Creer une commande\n");
        printf("2. Ajouter une ligne a une commande\n");
        printf("3. Supprimer une ligne d'une commande\n");
        printf("4. Modifier le statut d'une commande\n");
        printf("5. Annuler une commande\n");
        printf("6. Afficher toutes les commandes\n");
        printf("0. Retour au menu principal\n");

        choix = lireChoix();

        switch (choix)
        {
            case 1:
                creerCommandeMenu(b);
                break;

            case 2:
                ajouterLigneMenu(b);
                break;

            case 3:
                supprimerLigneMenu(b);
                break;

            case 4:
                modifierStatutMenu(b);
                break;

            case 5:
                annulerCommandeMenu(b);
                break;

            case 6:
                afficherToutesCommandesMenu(b);
                break;

            case 0:
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 0);
}


/* ============================================================
   5. STATISTIQUES
   ============================================================ */

/* Fonction provisoire */

static void afficherChiffreAffaires(BOUTIQUE *b)
{
    (void)b;

    printf("\n===== STATISTIQUES =====\n");
    printf("Le module statistique n'est pas encore integre.\n");
}


/* Sous-menu statistiques */

static void menuStatistiques(BOUTIQUE *b)
{
    int choix;

    do
    {
        printf("\n===== STATISTIQUES =====\n");
        printf("1. Chiffre d'affaires global\n");
        printf("0. Retour au menu principal\n");

        choix = lireChoix();

        switch (choix)
        {
            case 1:
                afficherChiffreAffaires(b);
                break;

            case 0:
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 0);
}


/* ============================================================
   6. PROGRAMME PRINCIPAL
   ============================================================ */

int main(void)
{
    int choix;

    BOUTIQUE boutique;
    char nomBoutique[TAILLE_NOM_BOUTIQUE];

    printf("========================================\n");
    printf("       SHOPFLOW - GESTION BOUTIQUE      \n");
    printf("========================================\n");

    printf("Nom de la boutique : ");
    lireChaine(nomBoutique, TAILLE_NOM_BOUTIQUE);

    initialiserBoutique(&boutique, nomBoutique);

    printf("\nBoutique %s initialisee avec succes.\n",
           boutique.nom);

    do
    {
        printf("\n========== MENU PRINCIPAL ==========\n");
        printf("1. Gestion des produits\n");
        printf("2. Gestion des clients\n");
        printf("3. Gestion des commandes\n");
        printf("4. Statistiques\n");
        printf("0. Quitter\n");

        choix = lireChoix();

        switch (choix)
        {
            case 1:
                menuProduits(&boutique);
                break;

            case 2:
                menuClients(&boutique);
                break;

            case 3:
                menuCommandes(&boutique);
                break;

            case 4:
                menuStatistiques(&boutique);
                break;

            case 0:
                printf("\nFermeture de ShopFlow...\n");
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 0);

    /* Liberation de toute la memoire dynamique */

    char message[TAILLE_MESSAGE];

    detruireBoutique(&boutique, message);

    afficherMessage(message);

    return EXIT_SUCCESS;
}
