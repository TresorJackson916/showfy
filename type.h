#ifndef TYPES_H
#define TYPES_H

/* Date d'une commande */
typedef struct {
    int jour;
    int mois;
    int annee;
} Date;

/* Adresse de livraison */
typedef struct {
    char rue[80];
    char ville[50];
    char codePostal[6];
    char pays[50];
} Adresse;

/* Produit du catalogue */
typedef struct {
    char reference[12];
    char designation[60];
    char categorie[30];
    float prixUnitaireHT;
    int quantiteStock;
    int seuilAlerte;
    int actif;
} Produit;

/* Ligne d'une commande */
typedef struct {
    char refProduit[12];
    char designation[60];
    int quantite;
    float prixUnitaireHT;
    float sousTotalHT;
} LigneCommande;

/* Commande d'un client */
typedef struct {
    int numero;
    int idClient;
    Date dateCommande;
    char statut[20];

    int nbLignes;
    int capaciteLignes;
    LigneCommande *lignes;

    float montantBrutHT;
    float tauxRemise;
    float montantRemise;
    float montantHT;
    float montantTVA;
    float montantTTC;
    float fraisPort;

    Adresse adresseLivraison;
} Commande;

/* Client de la boutique */
typedef struct {
    int idClient;
    char nom[50];
    char prenom[50];
    char email[80];
    char telephone[15];

    Adresse adresse;
    int pointsFidelite;

    int nbCommandes;
    int capaciteCommandes;
    Commande *commandes;

    int actif;
} Client;

/* Structure principale de la boutique */
typedef struct {
    char nom[50];

    Produit *produits;
    int nbProduits;
    int capaciteProduits;

    Client *clients;
    int nbClients;
    int capaciteClients;

    int numeroSuivant;
    int idClientSuivant;
} Boutique;

#endif