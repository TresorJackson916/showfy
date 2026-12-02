
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "client.h"
#include "utils.h"
Client *trouverClient(Boutique *b, int id) {
    for (int i = 0; i < b->nbClients; i++)
        if (b->clients[i].idClient == id)
            return &b->clients[i];
    return NULL;
}



void ajouterClient(Boutique *b)
{
    Client c = {0};

    saisirChaine("Nom : ", c.nom, sizeof(c.nom));
    saisirChaine("Prenom : ", c.prenom, sizeof(c.prenom));

    do {
        saisirChaine("Email : ", c.email, sizeof(c.email));

        if (!validerEmail(c.email) || emailExiste(b, c.email))
            printf("Email invalide ou deja utilise.\n");

    } while (!validerEmail(c.email) || emailExiste(b, c.email));

    do {
        saisirChaine("Telephone (10 chiffres) : ",
                     c.telephone, sizeof(c.telephone));

        if (!validerTelephone(c.telephone))
            printf("Telephone invalide.\n");

    } while (!validerTelephone(c.telephone));

    saisirChaine("Rue : ", c.adresse.rue, sizeof(c.adresse.rue));
    saisirChaine("Ville : ", c.adresse.ville, sizeof(c.adresse.ville));
    saisirChaine("Code postal : ",
                 c.adresse.codePostal, sizeof(c.adresse.codePostal));
    saisirChaine("Pays : ", c.adresse.pays, sizeof(c.adresse.pays));

    if (b->nbClients == b->capaciteClients)
    {
        int cap = b->capaciteClients ?
                  b->capaciteClients * 2 : 4;

        Client *tmp = realloc(b->clients, cap * sizeof(Client));

        if (!tmp)
        {
            printf("Erreur memoire.\n");
            return;
        }

        b->clients = tmp;
        b->capaciteClients = cap;
    }

    c.idClient = b->idClientSuivant++;
    c.actif = 1;

    b->clients[b->nbClients++] = c;

    printf("\nClient ajoute avec succes !\n");
    printf("Identifiant : %d\n", c.idClient);
}
void modifierClient(Boutique *b) {
    int id;
    printf("Identifiant du client : ");
    if (scanf("%d", &id) != 1) return;

    Client *c = trouverClient(b, id);
    if (!c || !c->actif) {
        printf("Client introuvable.\n");
        return;
    }

    char email[80];
    printf("Nouvel email : ");
    scanf("%79s", email);

    if (!strchr(email, '@') ||
        (strcmp(email, c->email) != 0 && emailExiste(b, email))) {
        printf("Email invalide ou deja utilise.\n");
        return;
    }

    strcpy(c->email, email);
    printf("Nouveau telephone : ");
    scanf("%14s", c->telephone);
    printf("Nouvelle rue : "); scanf(" %79[^\n]", c->adresse.rue);
    printf("Nouvelle ville : "); scanf(" %49[^\n]", c->adresse.ville);
    printf("Nouveau code postal : "); scanf("%5s", c->adresse.codePostal);
    printf("Nouveau pays : "); scanf(" %49[^\n]", c->adresse.pays);
    printf("Coordonnees modifiees.\n");
}

void supprimerClient(Boutique *b) {
    int id;
    printf("Identifiant du client : ");
    if (scanf("%d", &id) != 1) return;

    Client *c = trouverClient(b, id);
    if (!c || !c->actif) {
        printf("Client introuvable.\n");
        return;
    }

    for (int i = 0; i < c->nbCommandes; i++) {
        if (strcmp(c->commandes[i].statut, "ANNULEE") != 0) {
            printf("Suppression refusee : commandes non annulees.\n");
            return;
        }
    }

    c->actif = 0;
    printf("Client desactive avec succes.\n");
}

void afficherClients(const Boutique *b) {
    for (int i = 0; i < b->nbClients; i++) {
        const Client *c = &b->clients[i];
        if (!c->actif) continue;

        float ca = 0;
        int nbActives = 0;

        for (int j = 0; j < c->nbCommandes; j++) {
            if (strcmp(c->commandes[j].statut, "ANNULEE") != 0) {
                ca += c->commandes[j].montantTTC;
                nbActives++;
            }
        }

        printf("%d | %s %s | %d commande(s) | CA : %.2f EUR\n",
               c->idClient, c->prenom, c->nom, nbActives, ca);
    }
}

void afficherClient(const Boutique *b) {
    int id;
    printf("Identifiant du client : ");
    if (scanf("%d", &id) != 1) return;

    for (int i = 0; i < b->nbClients; i++) {
        const Client *c = &b->clients[i];
        if (c->idClient != id || !c->actif) continue;

        printf("%s %s | %s | %s\n", c->prenom, c->nom,
               c->email, c->telephone);
        printf("Adresse : %s, %s, %s, %s\n",
               c->adresse.rue, c->adresse.codePostal,
               c->adresse.ville, c->adresse.pays);
        printf("Points de fidelite : %d\n", c->pointsFidelite);
        printf("Historique des commandes :\n");

        for (int j = 0; j < c->nbCommandes; j++)
            printf("Commande %d | %s | %.2f EUR\n",
                   c->commandes[j].numero,
                   c->commandes[j].statut,
                   c->commandes[j].montantTTC);
        return;
    }
    printf("Client introuvable.\n");
}