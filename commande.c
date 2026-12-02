#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "commande.h"
#include "produit.h"
#include "client.h"

/* Recherche d'une commande */
Commande *trouverCommande(Boutique *b, int numero) {
    for (int i = 0; i < b->nbClients; i++)
        for (int j = 0; j < b->clients[i].nbCommandes; j++)
            if (b->clients[i].commandes[j].numero == numero)
                return &b->clients[i].commandes[j];

    return NULL;
}

/* Recherche un produit même s'il est désactivé */
static Produit *trouverProduitStock(Boutique *b, const char *ref) {
    for (int i = 0; i < b->nbProduits; i++)
        if (strcmp(b->produits[i].reference, ref) == 0)
            return &b->produits[i];

    return NULL;
}

/* Recalcul des montants */
void calculerMontants(Commande *c) {
    c->montantBrutHT = 0;

    for (int i = 0; i < c->nbLignes; i++)
        c->montantBrutHT += c->lignes[i].sousTotalHT;

    float brut = c->montantBrutHT;

    c->tauxRemise = brut >= 600 ? 0.15 :
                    brut >= 300 ? 0.10 :
                    brut >= 100 ? 0.05 : 0;

    c->montantRemise = brut * c->tauxRemise;
    c->montantHT = brut - c->montantRemise;
    c->montantTVA = c->montantHT * 0.20;
    c->fraisPort = brut < 60 ? 5.90 : 0;
    c->montantTTC = c->montantHT + c->montantTVA + c->fraisPort;
}

/* Mise à jour des points fidélité */
static void actualiserPoints(Client *cl, int ancien, int nouveau) {
    cl->pointsFidelite += nouveau - ancien;

    if (cl->pointsFidelite < 0)
        cl->pointsFidelite = 0;
}

/* Saisie d'une ligne de commande */
static int saisirLigne(Boutique *b, Commande *c) {
    char ref[12];
    int qte;

    printf("Reference du produit : ");
    if (scanf("%11s", ref) != 1)
        return 0;

    Produit *p = trouverProduit(b, ref);

    if (!p || !p->actif) {
        printf("Produit introuvable.\n");
        return 0;
    }

    for (int i = 0; i < c->nbLignes; i++) {
        if (strcmp(c->lignes[i].refProduit, ref) == 0) {
            printf("Produit deja present dans la commande.\n");
            return 0;
        }
    }

    printf("Quantite : ");
    if (scanf("%d", &qte) != 1 || qte <= 0 ||
        qte > p->quantiteStock) {
        printf("Quantite invalide ou stock insuffisant.\n");
        return 0;
    }

    if (c->nbLignes == c->capaciteLignes) {
        int cap = c->capaciteLignes ? c->capaciteLignes * 2 : 2;

        LigneCommande *tmp = realloc(
            c->lignes, cap * sizeof(LigneCommande));

        if (!tmp) {
            printf("Erreur d'allocation memoire.\n");
            return 0;
        }

        c->lignes = tmp;
        c->capaciteLignes = cap;
    }

    LigneCommande *l = &c->lignes[c->nbLignes++];

    strcpy(l->refProduit, p->reference);
    strcpy(l->designation, p->designation);
    l->quantite = qte;
    l->prixUnitaireHT = p->prixUnitaireHT;
    l->sousTotalHT = qte * p->prixUnitaireHT;

    p->quantiteStock -= qte;

    calculerMontants(c);

    printf("Produit ajoute a la commande.\n");
    return 1;
}

/* Création d'une commande */
void ajouterCommande(Boutique *b) {
    int id;

    printf("Identifiant du client : ");
    if (scanf("%d", &id) != 1)
        return;

    Client *cl = trouverClient(b, id);

    if (!cl || !cl->actif) {
        printf("Client introuvable.\n");
        return;
    }

    if (cl->nbCommandes == cl->capaciteCommandes) {
        int cap = cl->capaciteCommandes ?
                  cl->capaciteCommandes * 2 : 2;

        Commande *tmp = realloc(
            cl->commandes, cap * sizeof(Commande));

        if (!tmp)
            return;

        cl->commandes = tmp;
        cl->capaciteCommandes = cap;
    }

    Commande *c = &cl->commandes[cl->nbCommandes];
    *c = (Commande){0};

    c->numero = b->numeroSuivant++;
    c->idClient = id;
    strcpy(c->statut, "EN_COURS");
    c->adresseLivraison = cl->adresse;

    printf("Date (jour mois annee) : ");

    if (scanf("%d%d%d", &c->dateCommande.jour,
              &c->dateCommande.mois,
              &c->dateCommande.annee) != 3) {
        printf("Date invalide.\n");
        return;
    }

    if (!saisirLigne(b, c)) {
        free(c->lignes);
        *c = (Commande){0};
        return;
    }

    char choix;

    do {
        printf("Ajouter un autre produit ? (o/n) : ");

        if (scanf(" %c", &choix) != 1)
            break;

        if (choix == 'o' || choix == 'O')
            saisirLigne(b, c);

    } while (choix == 'o' || choix == 'O');

    cl->nbCommandes++;
    cl->pointsFidelite += (int)(c->montantTTC / 10);

    printf("Commande %d creee. Total TTC : %.2f EUR\n",
           c->numero, c->montantTTC);
}

/* Ajout d'une ligne */
void ajouterLigne(Boutique *b) {
    int num;

    printf("Numero de commande : ");
    if (scanf("%d", &num) != 1)
        return;

    Commande *c = trouverCommande(b, num);

    if (!c || strcmp(c->statut, "EN_COURS") != 0) {
        printf("Commande introuvable ou non modifiable.\n");
        return;
    }

    Client *cl = trouverClient(b, c->idClient);
    int ancien = (int)(c->montantTTC / 10);

    if (saisirLigne(b, c) && cl)
        actualiserPoints(cl, ancien, (int)(c->montantTTC / 10));
}

/* Suppression d'une ligne */
void supprimerLigne(Boutique *b) {
    int num;
    char ref[12];

    printf("Numero de commande : ");
    if (scanf("%d", &num) != 1)
        return;

    Commande *c = trouverCommande(b, num);

    if (!c || strcmp(c->statut, "EN_COURS") != 0) {
        printf("Commande introuvable ou non modifiable.\n");
        return;
    }

    printf("Reference du produit a retirer : ");
    if (scanf("%11s", ref) != 1)
        return;

    for (int i = 0; i < c->nbLignes; i++) {
        if (strcmp(c->lignes[i].refProduit, ref) == 0) {
            Client *cl = trouverClient(b, c->idClient);
            int ancien = (int)(c->montantTTC / 10);

            Produit *p = trouverProduitStock(b, ref);

            if (p)
                p->quantiteStock += c->lignes[i].quantite;

            for (int j = i; j < c->nbLignes - 1; j++)
                c->lignes[j] = c->lignes[j + 1];

            c->nbLignes--;
            calculerMontants(c);

            if (cl)
                actualiserPoints(cl, ancien,
                                 (int)(c->montantTTC / 10));

            printf("Ligne supprimee.\n");
            return;
        }
    }

    printf("Produit absent de la commande.\n");
}

/* Modification du statut */
void modifierStatut(Boutique *b) {
    int num;

    printf("Numero de commande : ");
    if (scanf("%d", &num) != 1)
        return;

    Commande *c = trouverCommande(b, num);

    if (!c) {
        printf("Commande introuvable.\n");
        return;
    }

    if (strcmp(c->statut, "EN_COURS") == 0)
        strcpy(c->statut, "EXPEDIEE");
    else if (strcmp(c->statut, "EXPEDIEE") == 0)
        strcpy(c->statut, "LIVREE");
    else {
        printf("Changement de statut impossible.\n");
        return;
    }

    printf("Nouveau statut : %s\n", c->statut);
}

/* Annulation d'une commande */
void annulerCommande(Boutique *b) {
    int num;

    printf("Numero de commande : ");
    if (scanf("%d", &num) != 1)
        return;

    Commande *c = trouverCommande(b, num);

    if (!c || strcmp(c->statut, "EN_COURS") != 0) {
        printf("Annulation impossible.\n");
        return;
    }

    Client *cl = trouverClient(b, c->idClient);

    for (int i = 0; i < c->nbLignes; i++) {
        Produit *p = trouverProduitStock(b, c->lignes[i].refProduit);

        if (p)
            p->quantiteStock += c->lignes[i].quantite;
    }

    if (cl)
        actualiserPoints(cl, (int)(c->montantTTC / 10), 0);

    strcpy(c->statut, "ANNULEE");

    printf("Commande annulee. Stock restitue.\n");
}

/* Affichage des commandes */
void afficherCommandes(const Boutique *b) {
    for (int i = 0; i < b->nbClients; i++) {
        for (int j = 0; j < b->clients[i].nbCommandes; j++) {
            const Commande *c = &b->clients[i].commandes[j];

            printf("%d | Client %d | %s | %.2f EUR\n",
                   c->numero, c->idClient,
                   c->statut, c->montantTTC);
        }
    }
}

/* Affichage d'une commande */
void afficherCommande(const Boutique *b) {
    int num;

    printf("Numero de commande : ");
    if (scanf("%d", &num) != 1)
        return;

    for (int i = 0; i < b->nbClients; i++) {
        for (int j = 0; j < b->clients[i].nbCommandes; j++) {
            const Commande *c = &b->clients[i].commandes[j];

            if (c->numero != num)
                continue;

            printf("\nCommande %d | Statut : %s\n",
                   c->numero, c->statut);

            for (int k = 0; k < c->nbLignes; k++) {
                printf("%s | %d x %.2f = %.2f EUR\n",
                       c->lignes[k].designation,
                       c->lignes[k].quantite,
                       c->lignes[k].prixUnitaireHT,
                       c->lignes[k].sousTotalHT);
            }

            printf("Total HT : %.2f | TVA : %.2f | Port : %.2f\n",
                   c->montantHT, c->montantTVA, c->fraisPort);

            printf("Total TTC : %.2f EUR\n", c->montantTTC);
            return;
        }
    }

    printf("Commande introuvable.\n");
}