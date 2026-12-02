# 🏪 SHOWFY – Gestion d'une boutique commerciale

## 📌 1. Présentation du projet

**Showfy** est une application de gestion commerciale développée en langage C dans le cadre d'un projet académique.

Elle permet de gérer les principales activités d'une boutique commerciale : les produits, les clients, les commandes et les statistiques de vente.

L'application fonctionne à partir d'une interface en console et repose sur une architecture modulaire permettant de faciliter la maintenance, la compréhension et l'évolution du programme.

## 🎯 2. Objectifs du projet

Les principaux objectifs de ShopFlow sont :

- Faciliter la gestion des produits et des stocks.
- Assurer le suivi des informations clients.
- Gérer les commandes et leurs différentes lignes.
- Calculer le chiffre d'affaires de la boutique.
- Produire des statistiques pour analyser les performances commerciales.
- Mettre en pratique les principes de programmation modulaire en langage C.

## ⚙️ 3. Fonctionnalités principales

### 📦 A. Gestion des produits

- Ajouter un produit.
- Modifier les informations d'un produit.
- Supprimer ou désactiver un produit.
- Afficher la liste des produits.
- Rechercher un produit par référence ou désignation.
- Contrôler les quantités disponibles en stock.
- Détecter les stocks faibles grâce aux seuils d'alerte.

### 👤 B. Gestion des clients

- Ajouter un nouveau client.
- Modifier les informations d'un client.
- Supprimer ou désactiver un client.
- Afficher la liste des clients.
- Consulter les informations détaillées d'un client.
- Consulter l'historique de ses commandes.
- Suivre ses points de fidélité.

### 🛒 C. Gestion des commandes

- Créer une commande.
- Ajouter des lignes à une commande.
- Supprimer une ligne de commande.
- Modifier le statut d'une commande.
- Annuler une commande.
- Afficher toutes les commandes.
- Consulter les détails d'une commande.
- Calculer les montants hors taxes (HT) et toutes taxes comprises (TTC).

### 📊 D. Gestion des statistiques

- Calculer le chiffre d'affaires TTC.
- Afficher les statistiques générales de la boutique.
- Produire des statistiques par catégorie de produits.
- Établir le palmarès des meilleurs clients.
- Classer les produits les plus vendus.
- Identifier les produits dont le stock atteint le seuil d'alerte.

## 🗂️ 4. Organisation du projet

Showfy adopte une architecture modulaire dans laquelle chaque fichier est associé à une responsabilité précise.

| Fichier | Rôle |
|---|---|
| `main.c` | Point d'entrée et navigation principale |
| `type.h` | Déclaration des structures de données |
| `initialisation.c` | Initialisation des données de démonstration |
| `initialisation.h` | Prototypes des fonctions d'initialisation |
| `produit.c` | Gestion des produits |
| `produit.h` | Prototypes des fonctions produits |
| `client.c` | Gestion des clients |
| `client.h` | Prototypes des fonctions clients |
| `commande.c` | Gestion des commandes |
| `commande.h` | Prototypes des fonctions commandes |
| `statistique.c` | Calcul et affichage des statistiques |
| `statistique.h` | Prototypes des fonctions statistiques |
| `utils.c` | Fonctions utilitaires et contrôles de saisie |
| `utils.h` | Prototypes des fonctions utilitaires |

## 🛠️ 5. Technologies utilisées

| Technologie | Utilisation |
|---|---|
| Langage C | Développement de l'application |
| GNU C11 | Standard du langage |
| GCC (MinGW) | Compilation |
| CLion | Environnement de développement |
| CMake | Gestion du système de compilation |
| Ninja | Générateur de compilation |
| Git | Gestion des versions |
| GitHub | Hébergement du projet |

## 🚀 6. Installation et compilation

### Prérequis

Pour compiler et exécuter Showfy les outils suivants sont nécessaires :

- CLion ou un environnement compatible avec le langage C.
- GCC / MinGW.
- CMake.
- Ninja.

### Méthode 1 : Compilation avec CLion

1. Cloner le dépôt GitHub.
2. Ouvrir le dossier du projet dans CLion.
3. Vérifier la configuration CMake.
4. Vérifier que tous les fichiers `.c` sont ajoutés à la cible exécutable.
5. Cliquer sur **Build Project**.
6. Exécuter le programme.

### Méthode 2 : Compilation avec GCC et CMake

Cloner le dépôt :

```bash
git clone https://github.com/TresorJackson916/showfy.git
```

Accéder au dossier :

```bash
cd showfy
```

Configurer le projet :

```bash
cmake -S . -B build -G Ninja
```

Compiler :

```bash
cmake --build build
```

L'exécutable généré se trouve dans le dossier de compilation. Son emplacement exact dépend de la configuration CMake.

## 🧠 7. Concepts de programmation mis en pratique

Ce projet permet de mettre en application plusieurs notions fondamentales de programmation en C :

- Programmation modulaire avec les fichiers `.c
