Serrure connectée – Programmation API Socket en C

## Présentation générale

Ce projet a pour objectif la réalisation d’une **application de gestion d’accès** simulant le fonctionnement d’une **serrure connectée**.  
Il repose sur une architecture **client / serveur TCP IPv4**, développée en langage **C**, et permet de gérer l’accès à un logement entre un **propriétaire** et un **locataire**.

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

---

## 📂 Organisation du projet

```text
.
├── server.c           # Serveur TCP représentant la serrure
├── client.c           # Client TCP (propriétaire ou locataire)
├── owner_code.txt     # Mot de passe du propriétaire
├── history.log        # Historique des tentatives d’accès
└── README.md
Compilation
bash
Copier le code
gcc -Wall -Wextra -o server server.c
gcc -Wall -Wextra -o client client.c
Exécution
Lancement du serveur
bash
Copier le code
./server <port>
Exemple :

bash
Copier le code
./server 8888
Lancement d’un client
bash
Copier le code
./client <adresse_ip> <port>
Exemple :

bash
Copier le code
./client 127.0.0.1 8888
Rôles et fonctionnalités
Le système distingue deux types d’utilisateurs : le propriétaire (OWNER) et le locataire (TENANT).

Propriétaire (OWNER)
Le mot de passe du propriétaire est défini dans le fichier :

text
Copier le code
owner_code.txt
Commandes disponibles :

text
Copier le code
ROLE OWNER <pseudo> <mot_de_passe>
SETCODE <123456>
SETDURATION <secondes>
Fonctionnalités :

Authentification sécurisée par mot de passe

Réception du code d’accès généré par le serveur

Modification manuelle du code d’accès

Définition de la durée de validité du code (location)

Réception d’alertes en cas de tentatives suspectes

Locataire (TENANT)
Commandes disponibles :

text
Copier le code
ROLE TENANT
TRY <123456>
Fonctionnalités :

Saisie du code d’accès à la serrure

Limitation à trois tentatives

Déclenchement d’une alarme après trois échecs

Enregistrement des tentatives dans un fichier d’historique

Sécurité et gestion des accès
Le code d’accès est composé de 6 chiffres

Après 3 tentatives incorrectes :

une alarme est déclenchée

le propriétaire est immédiatement averti

le code d’accès est automatiquement régénéré

À la fin de la durée de location :

le code est modifié automatiquement

le nouveau code est envoyé au propriétaire

Historique des accès
Toutes les tentatives effectuées par les locataires sont enregistrées dans le fichier :

text
Copier le code
history.log
Ce fichier permet de conserver une trace des accès et des tentatives échouées.

Jalons réalisés
 Jalon 1 – Client / Serveur TCP
Création d’une communication TCP IPv4

Échange de messages entre client et serveur

Commande /quit

Fermeture propre des sockets

✔ Jalon 2 – Serveur multi-clients
Gestion de plusieurs clients simultanément

Utilisation de la fonction poll()

Stockage des clients dans une liste chaînée

✔ Jalon 3 – Gestion d’accès
Mise en place des rôles OWNER et TENANT

Génération et modification du code d’accès

Limitation des tentatives

Gestion des alarmes et alertes

Durée de validité du code

Historique des accès

👨‍💻 Travail en équipe
Le projet a été réalisé en binôme.
Les tâches ont été réparties entre :

conception de l’architecture réseau

implémentation des communications client/serveur

gestion des rôles et de la sécurité

tests et validation des fonctionnalités


