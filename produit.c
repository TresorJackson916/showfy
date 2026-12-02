

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "produit.h"
#include "utils.h"
Produit *trouverProduit(Boutique *b, const char *ref) {
    for (int i = 0; i < b->nbProduits; i++)
        if (b->produits[i].actif &&
            strcmp(b->produits[i].reference, ref) == 0)
            return &b->produits[i];
    return NULL;
}



void ajouterProduit(Boutique *b) {
    Produit p = {0};
    printf("Reference : "); scanf("%11s", p.reference);
    if (referenceExiste(b, p.reference)) {
        printf("Reference deja utilisee.\n"); return;
    }
    printf("Designation : "); scanf(" %59[^\n]", p.designation);
    printf("Categorie : "); scanf(" %29[^\n]", p.categorie);
    printf("Prix HT : "); scanf("%f", &p.prixUnitaireHT);
    printf("Quantite : "); scanf("%d", &p.quantiteStock);
    printf("Seuil : "); scanf("%d", &p.seuilAlerte);

    if (p.prixUnitaireHT <= 0 || p.quantiteStock < 0 ||
        p.seuilAlerte < 0) {
        printf("Valeurs invalides.\n"); return;
    }
    p.actif = 1;
    if (b->nbProduits == b->capaciteProduits) {
        int cap = b->capaciteProduits ? b->capaciteProduits * 2 : 5;
        Produit *tmp = realloc(b->produits, cap * sizeof(Produit));
        if (!tmp) { printf("Erreur memoire.\n"); return; }
        b->produits = tmp; b->capaciteProduits = cap;
    }
    b->produits[b->nbProduits++] = p;
    printf("Produit ajoute.\n");
}

void modifierProduit(Boutique *b) {
    char ref[12];
    Produit nouveau;

    printf("Reference du produit : ");
    scanf("%11s", ref);

    Produit *p = trouverProduit(b, ref);
    if (!p) {
        printf("Produit introuvable.\n");
        return;
    }

    nouveau = *p;  // Copie des anciennes informations

    printf("Nouvelle designation : ");
    scanf(" %59[^\n]", nouveau.designation);

    printf("Nouvelle categorie : ");
    scanf(" %29[^\n]", nouveau.categorie);

    printf("Nouveau prix HT : ");
    if (scanf("%f", &nouveau.prixUnitaireHT) != 1 ||
        nouveau.prixUnitaireHT <= 0) {
        printf("Prix invalide.\n");
        while (getchar() != '\n');
        return;
        }

    printf("Nouvelle quantite : ");
    if (scanf("%d", &nouveau.quantiteStock) != 1 ||
        nouveau.quantiteStock < 0) {
        printf("Quantite invalide.\n");
        while (getchar() != '\n');
        return;
        }

    printf("Nouveau seuil d'alerte : ");
    if (scanf("%d", &nouveau.seuilAlerte) != 1 ||
        nouveau.seuilAlerte < 0) {
        printf("Seuil invalide.\n");
        while (getchar() != '\n');
        return;
        }

    *p = nouveau;  // Validation de toutes les modifications
    printf("Produit modifie avec succes.\n");
}


void supprimerProduit(Boutique *b) {
    char ref[12];
    printf("Reference : "); scanf("%11s", ref);
    Produit *p = trouverProduit(b, ref);
    if (!p) { printf("Produit introuvable.\n"); return; }
    p->actif = 0;
    printf("Produit supprime.\n");
}

void afficherProduits(const Boutique *b) {
    int n = 0;
    for (int i = 0; i < b->nbProduits; i++) {
        Produit p = b->produits[i];
        if (p.actif) {
            printf("%s | %s | %s | %.2f EUR | Stock : %d | Seuil : %d\n",
                   p.reference, p.designation, p.categorie,
                   p.prixUnitaireHT, p.quantiteStock, p.seuilAlerte);
            n++;
        }
    }
    if (!n) printf("Aucun produit.\n");
}

void rechercherProduit(const Boutique *b) {
    char mot[60];
    int n = 0;
    printf("Reference ou designation : "); scanf(" %59[^\n]", mot);
    for (int i = 0; i < b->nbProduits; i++) {
        Produit p = b->produits[i];
        if (p.actif && (strcmp(p.reference, mot) == 0 ||
                          strstr(p.designation, mot) != NULL)) {
            printf("%s | %s | %.2f EUR | Stock : %d | Seuil : %d\n",
                   p.reference, p.designation, p.prixUnitaireHT,
                   p.quantiteStock, p.seuilAlerte);
            n++;
        }
    }
    if (!n) printf("Aucun produit trouve.\n");
}
