Serrure connectée : Programmation API Socket en C

## Présentation générale

Ce projet a pour objectif la réalisation d’une **application de gestion d’accès** simulant le fonctionnement d’une **serrure connectée**.  
Il repose sur une architecture **client / serveur TCP IPv4**, développée en langage **C**, et permet de gérer l’accès à un logement entre ¯un **propriétaire** et un **locataire**.

Le serveur représente la serrure, tandis que les clients représentent les utilisateurs.  
Les échanges se font via des commandes textuelles envoyées sur une connexion TCP.

Le projet est réalisé dans le cadre du module **Programmation API Socket** et suit une progression par **jalons**, correspondant aux différentes fonctionnalités demandées.

---

##  Technologies et outils

- **Langage** : C  
- **Réseau** : Sockets TCP IPv4  
- **Multiplexage** : `poll()`  
- **Système** : Linux / macOS  
- **Compilation** : `gcc`

## 📂 Organisation du projet

```text
.
├── server.c           # Serveur TCP représentant la serrure
├── client.c           # Client TCP (propriétaire ou locataire)
├── owner_code.txt     # Mot de passe du propriétaire
├── history.log        # Historique des tentatives d’accès
└── README.md
Compilation

gcc -o server server.c
gcc  -o client client.c
Exécution
Lancement du serveur

./server <port>
Exemple : ./client 

Lancement d’un client

./client <adresse_ip> <port>
Exemple :

./client 127.0.0.1 8888
```

## Rôles et fonctionnalités <br>
Le système distingue deux types d’utilisateurs : le propriétaire (OWNER) et le locataire (TENANT). <br>

Propriétaire (OWNER) <br>
Le mot de passe du propriétaire est défini dans le fichier :  owner_code.txt <br>
Commandes disponibles : <br>
ROLE OWNER <pseudo> <mot_de_passe> <br>
SETCODE <123456> SETDURATION <secondes> <br>

## Fonctionnalités : <br>

Authentification sécurisée par mot de passe <br>
Réception du code d’accès généré par le serveur <br>
Modification manuelle du code d’accès <br>
Définition de la durée de validité du code (location) <br>
Réception d’alertes en cas de tentatives suspectes <br>

## Locataire (TENANT) <br>
Commandes disponibles :  <br>
ROLE TENANT <br>
TRY <123456> <br>

## Fonctionnalités : <br>
Saisie du code d’accès à la serrure <br>
Limitation à trois tentatives <br>
Déclenchement d’une alarme après trois échecs <br>
Enregistrement des tentatives dans un fichier d’historique <br>

## Sécurité et gestion des accès <br>
Le code d’accès est composé de 6 chiffres <br>
Après 3 tentatives incorrectes : une alarme est déclenchée, le propriétaire est immédiatement averti et le code d’accès est automatiquement régénéré. <br>
À la fin de la durée de location : le code est modifié automatiquement le nouveau code est envoyé au propriétaire <br>

## Historique des accès <br>
Toutes les tentatives effectuées par les locataires sont enregistrées dans le fichier history.log <br>
Ce fichier permet de conserver une trace des accès et des tentatives échouées. <br>

## Jalons réalisés <br>
Jalon 1 : Client / Serveur TCP <br>
  Création d’une communication TCP IPv4 <br>
  Échange de messages entre client et serveur <br>
  Commande /quit <br>
  Fermeture propre des sockets <br>
  
## Jalon 2 : Serveur multi-clients <br>
Gestion de plusieurs clients simultanément <br>
Utilisation de la fonction poll() <br>
Stockage des clients dans une liste chaînée <br>

## Jalon 3 : Gestion d’accès <br>
Mise en place des rôles OWNER et TENANT <br>
Génération et modification du code d’accès <br>
Limitation des tentatives <br>
Gestion des alarmes et alertes <br>
Durée de validité du code <br>
Historique des accès <br>


