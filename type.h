#ifndef TYPE_H
#define TYPE_H
//tailles des champs de caractères//
#define TAILLE_NOM_BOUTIQUE 50
#define TAILLE_RUE 80
#define TAILLE_VILLE 50
#define TAILLE_CODE_POSTAL 6
#define TAILLE_PAYS 50
#define TAILLE_REFERENCE 12
#define TAILLE_DESIGNATION 60
#define TAILLE_CATEGORIES 30
#define TAILLE_STATUT 20
#define TAILLE_NOM 50
#define TAILLE_PRENOM 50
#define TAILLE_EMAIL 80
#define TAILLE_TELEPHONE 15
#define TAILLE_MESSAGE 200
#define STATUT_EN_COURS "EN_COURS"
#define STATUT_EXPEDIEE "EXPEDIEE"
#define STATUT_LIVREE "LIVREE"
#define STATUT_ANNULEE "ANNULEE"

/* Messages de succes */
#define MSG_PRODUIT_AJOUTE "Produit ajoute avec succes."
#define MSG_PRODUIT_MODIFIE "Produit modifie avec succes."
#define MSG_PRODUIT_SUPPRIME "Produit supprime avec succes."
#define MSG_SUCCES_PRODUIT_AJOUTE "Produit ajoute avec succes."
#define MSG_SUCCES_PRODUIT_MODIFIE "Produit modifie avec succes."
#define MSG_SUCCES_PRODUIT_SUPPRIME "Produit supprime avec succes."


#define MSG_CLIENT_AJOUTE "Client ajoute avec succes."
#define MSG_CLIENT_MODIFIE "Client modifie avec succes."
#define MSG_CLIENT_SUPPRIME "Client supprime avec succes."

#define MSG_COMMANDE_AJOUTEE "Commande ajoutee avec succes."
#define MSG_LIGNE_AJOUTEE "Ligne ajoutee avec succes."
#define MSG_LIGNE_SUPPRIMEE "Ligne supprimee avec succes."
#define MSG_STATUT_MODIFIE "Statut modifie avec succes."
#define MSG_COMMANDE_ANNULEE "Commande annulee avec succes."

#define MSG_BOUTIQUE_INITIALISEE "Boutique initialisee avec succes."
#define MSG_BOUTIQUE_DETRUITE "Boutique detruite avec succes."

/* Messages d'erreur generiques */
#define MSG_ERREUR_BOUTIQUE_NULL "Erreur : boutique inexistante."
#define MSG_ERREUR_CLIENT_NULL "Erreur : client inexistant."
#define MSG_ERREUR_CLIENT_INACTIF "Erreur : client inactif."
#define MSG_ERREUR_PRODUIT_NULL "Erreur : produit inexistant."
#define MSG_ERREUR_PRODUIT_INACTIF "Erreur : produit inactif."
#define MSG_ERREUR_COMMANDE_NULL "Erreur : commande inexistante."
#define MSG_ERREUR_ALLOCATION "Erreur : allocation memoire impossible."
#define MSG_ERREUR_CAPACITE "Erreur : capacite maximale atteinte."
#define MSG_ERREUR_DOUBLON "Erreur : element deja existant."
#define MSG_ERREUR_NON_TROUVE "Erreur : element introuvable."

/* Messages d'erreur lies aux commandes */
#define MSG_ERREUR_STOCK "Erreur : stock insuffisant."
#define MSG_ERREUR_STATUT "Erreur : statut de commande invalide."
#define MSG_ERREUR_ANNULATION "Erreur : annulation impossible."
#define MSG_ERREUR_PRODUIT_UTILISE "Erreur : produit utilise dans une commande non annulee."
#define MSG_ERREUR_CLIENT_COMMANDES "Erreur : client possedant une commande non annulee."
/* Messages generiques */
#define MSG_ERREUR_PARAMETRES "Erreur : parametres invalides."
#define MSG_ERREUR_STRUCTURE "Erreur : structure de donnees invalide."
#define MSG_ERREUR_RECHERCHE_VIDE "Erreur : champ de recherche vide."
#define PREFIXE_ERREUR "Erreur :"

/* Messages de validation des clients */
#define MSG_SUCCES_CLIENT_VALIDE "Client valide."
#define MSG_SUCCES_EMAIL_DISPONIBLE "Email disponible."

/* Messages de succes des clients */
#define MSG_SUCCES_CLIENT_AJOUTE "Client ajoute avec succes."
#define MSG_SUCCES_CLIENT_MODIFIE "Client modifie avec succes."
#define MSG_SUCCES_CLIENT_SUPPRIME "Client supprime avec succes."
#define MSG_SUCCES_CLIENT_DETRUIT "Client detruit avec succes."
#define MSG_SUCCES_CLIENT_RECHERCHE "Client trouve avec succes."

/* Messages d'erreur des clients */
#define MSG_ERREUR_EMAIL_EXISTANT "Erreur : email deja utilise."
#define MSG_ERREUR_CLIENT_INTROUVABLE "Erreur : client introuvable."
#define MSG_ERREUR_CLIENT_SUPPRIME "Erreur : suppression du client impossible."

#define MSG_SUCCES_PRODUIT_VALIDE "Produit valide."
#define MSG_ERREUR_REFERENCE_EXISTANTE "Erreur : reference deja utilisee."
#define MSG_SUCCES_REFERENCE_DISPONIBLE "Reference disponible."
#define MSG_ERREUR_PRODUIT_INTROUVABLE "Erreur : produit introuvable."
#define MSG_SUCCES_RECHERCHE "Element trouve avec succes."

#define MSG_SUCCES_COMMANDE_VALIDE "Commande valide."
#define MSG_SUCCES_NUMERO_DISPONIBLE "Numero de commande disponible."
#define MSG_SUCCES_MONTANTS_CALCULES "Montants calcules avec succes."
#define MSG_SUCCES_COMMANDE_AJOUTEE "Commande ajoutee avec succes."
#define MSG_ERREUR_COMMANDE_INTROUVABLE "Erreur : commande introuvable."
#define MSG_ERREUR_STOCK_INSUFFISANT "Erreur : stock insuffisant."
#define MSG_ERREUR_LIGNE_EXISTANTE "Erreur : ligne deja presente."
#define MSG_SUCCES_LIGNE_AJOUTEE "Ligne ajoutee avec succes."
#define MSG_ERREUR_LIGNE_INTROUVABLE "Erreur : ligne introuvable."
#define MSG_SUCCES_LIGNE_SUPPRIMEE "Ligne supprimee avec succes."
#define MSG_ERREUR_TRANSITION_STATUT "Erreur : transition de statut impossible."
#define MSG_SUCCES_COMMANDE_ANNULEE "Commande annulee avec succes."

//structure date//
typedef struct
{
    int jour;
    int mois;
    int annee;
} DATE;

//structure adresse//
typedef struct {
    char rue[TAILLE_RUE];
    char ville[TAILLE_VILLE];
    char codePostal[TAILLE_CODE_POSTAL];
    char  pays[TAILLE_PAYS];

} ADRESSE;

//structure produit//
typedef struct {
    char reference[TAILLE_REFERENCE];
    char designation[TAILLE_DESIGNATION];
    char categorie[TAILLE_CATEGORIES];
    float prixUnitaireHT;
    int quantiteStock;
    int seuilAlerte;
    int actif;

}PRODUIT;

//structure ligne de commande//
typedef struct {
    char refProduit[TAILLE_REFERENCE];
    char designation[TAILLE_DESIGNATION];
    int quantite ;
    float prixUnitaireHT;
    float sousTotalHT;

}LIGNECOMMANDE;

// Structure commande
typedef struct
{
    int numero;
    int idClient;
    DATE dateCommande;

    char statut[TAILLE_STATUT];

    int nbLignes;
    int capaciteLignes;
    LIGNECOMMANDE *lignes;

    float montantBrutHT;
    float tauxRemise;
    float montantRemise;
    float montantHT;
    float montantTVA;
    float montantTTC;
    float fraisPort;

    ADRESSE adresseLivraison;

} COMMANDE;


// structure client
typedef struct
{
    int idClient;

    char nom[TAILLE_NOM];
    char prenom[TAILLE_PRENOM];
    char email[TAILLE_EMAIL];
    char telephone[TAILLE_TELEPHONE];

    ADRESSE adresse;

    int pointsFidelite;

    int nbCommandes;
    int capaciteCommandes;

    COMMANDE *commandes;

    int actif;

} CLIENT;

typedef struct {
    char nom[TAILLE_NOM_BOUTIQUE];

    PRODUIT *produits;
    int nbProduits;
    int capaciteProduits;

    CLIENT *clients;
    int nbClients;
    int capaciteClients;

    int numeroSuivant;
    int idClientSuivant;

} BOUTIQUE;

#endif // TYPE_H
