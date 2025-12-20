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

Rôles et fonctionnalités Le système distingue deux types d’utilisateurs : 
le propriétaire (OWNER) et le locataire (TENANT). 
Propriétaire (OWNER) 
Le mot de passe du propriétaire est défini dans le fichier :  owner_code.txt 
Commandes disponibles :
ROLE OWNER <pseudo> <mot_de_passe> 
SETCODE <123456> SETDURATION <secondes> 
Fonctionnalités : 

Authentification sécurisée par mot de passe 
Réception du code d’accès généré par le serveur 
Modification manuelle du code d’accès 
Définition de la durée de validité du code (location) 
Réception d’alertes en cas de tentatives suspectes 

Locataire (TENANT) 
Commandes disponibles :  
ROLE TENANT 
TRY <123456> 

Fonctionnalités : 
Saisie du code d’accès à la serrure 
Limitation à trois tentatives 
Déclenchement d’une alarme après trois échecs 
Enregistrement des tentatives dans un fichier d’historique 

Sécurité et gestion des accès 
Le code d’accès est composé de 6 chiffres 
Après 3 tentatives incorrectes : une alarme est déclenchée, le propriétaire est immédiatement averti et le code d’accès est automatiquement régénéré.
À la fin de la durée de location : le code est modifié automatiquement le nouveau code est envoyé au propriétaire

Historique des accès 
Toutes les tentatives effectuées par les locataires sont enregistrées dans le fichier history.log 
Ce fichier permet de conserver une trace des accès et des tentatives échouées. 

Jalons réalisés 
Jalon 1 : Client / Serveur TCP 
  Création d’une communication TCP IPv4 
  Échange de messages entre client et serveur 
  Commande /quit 
  Fermeture propre des sockets 
  
Jalon 2 : Serveur multi-clients 
Gestion de plusieurs clients simultanément 
Utilisation de la fonction poll() 
Stockage des clients dans une liste chaînée 

Jalon 3 : Gestion d’accès 
Mise en place des rôles OWNER et TENANT 
Génération et modification du code d’accès 
Limitation des tentatives 
Gestion des alarmes et alertes 
Durée de validité du code 
Historique des accès 


