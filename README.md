# Projet API Socket – Serrure connectée (C)

## Description
Ce projet consiste à développer une **application de gestion d’accès en C** simulant une serrure connectée.  
Le système repose sur une architecture **client / serveur TCP IPv4** et permet à un **propriétaire (OWNER)** et à un **locataire (TENANT)** d’interagir avec la serrure via des commandes textuelles.

Le serveur représente la serrure, tandis que les clients représentent les utilisateurs.

Le projet est réalisé dans le cadre du module **Programmation API Socket en C** et suit une progression par **jalons**.

##  Technologies utilisées
- Langage : **C**
- Réseau : **Sockets TCP IPv4**
- Multiplexage : **poll()**
- Système : **Linux / macOS**
- Compilation : `gcc`

---

## Organisation du projet

# Serveur TCP (serrure)
 client.c           # Client TCP (propriétaire / locataire)
 owner_code.txt     # Mot de passe du propriétaire
 history.log        # Historique des tentatives du locataire
 README.md

## Compilation
gcc client.c -o client
gcc server.c -o server

## Exécution

./server __NUMERO_PORT__
./client __IP__ __NUMERO_PORT__

## Rôles et commandes
### Propriétaire (OWNER)

Avant de se connecter en tant que propriétaire, le mot de passe doit être défini dans le fichier owner_code.txt

Commandes disponibles :

ROLE OWNER <pseudo> <mot_de_passe>
SETCODE <123456>
SETDURATION <secondes>
#### Fonctionnalités :

  Authentification par mot de passe
  Réception et modification du code d’accès
  Définition de la durée de validité du code
  Réception d’alertes en cas d’intrusion

## Locataire (TENANT)

Commandes disponibles :

  ROLE TENANT
  TRY <123456>

Fonctionnalités :

Saisie du code d’accès
Maximum 3 tentatives
Déclenchement d’une alarme après 3 échecs
Tentatives enregistrées dans history.log

Gestion de la sécurité
Le code d’accès est composé de 6 chiffres

Après 3 tentatives incorrectes :
Une alarme est déclenchée
Le propriétaire est alerté
Le code est automatiquement régénéré
À la fin de la durée de location :
Le code est modifié automatiquement
Le nouveau code est envoyé au propriétaire

Historique
Toutes les tentatives du locataire sont enregistrées dans le fichier history.log

Jalons réalisés
Jalon 1 : Client / Serveur TCP

Connexion TCP IPv4
Échange de messages
Commande /quit
Fermeture propre des sockets

Jalon 2 : Serveur multi-clients

Gestion de plusieurs clients
Utilisation de poll()
Liste chaînée pour stocker les clients

Jalon 3 : Gestion d’accès

Rôles OWNER / TENANT

Code d’accès dynamique\n
Tentatives limitées\n
Alarme et alertes\n
Durée de location\n
Historique des accès\n

