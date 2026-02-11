# Grille travail — Gestion logistique Livraison

## 1. MCD, MLD, MPD
À rédiger par l’étudiant pour les modules **Client** et **Commande** (tables CLIENT, COMMANDE, relation 1-N).

---

## 2. CRUD (implémentés)
- **Client** : ajouter, afficher, modifier, supprimer (dans `Client`, requêtes préparées).
- **Commande** : ajouter (ID auto), afficher, modifier, supprimer (dans `Commande`, requêtes préparées).

---

## 3. Git / GitHub
À mettre en place par l’étudiant (création dépôt, commits, branches si besoin).

---

## 4. Trois métiers par module

### 4.1 Recherche et tri multicritères (≥ 3 critères)
- **Clients** (onglet « Recherche & Stats — Clients »)  
  Critères : **Nom**, **Prénom**, **Email**.  
  Tri : **Nom**, **Prénom**, **Email** (ascendant/descendant).  
  Méthodes : `Client::rechercher()`, `Client::trier()`.

- **Commandes** (onglet « Recherche & Stats — Commandes »)  
  Critères : **ID Commande**, **Statut**, **ID Client**.  
  Tri : **Date**, **Montant**, **Statut** (ascendant/descendant).  
  Méthodes : `Commande::rechercher()`, `Commande::trier()`.

### 4.2 Statistiques avec graphiques (mise à jour à chaque changement en base)
- **Clients** : graphique en barres « Clients par initiale du nom » (`Client::statistiquesParInitiale()`).  
  Recalcul après chaque ajout/modification/suppression de client.

- **Commandes** : graphique en barres « Commandes par statut » (`Commande::statistiquesParStatut()`).  
  Recalcul après chaque ajout/modification/suppression de commande.

### 4.3 Génération d’un document (un seul type)
- **PDF** pour les deux modules :  
  Boutons « Exporter en PDF » dans les onglets Recherche & Stats.  
  Exporte la table affichée (clients ou commandes) en PDF.

---

## 5. Deux autres métiers par module

### Clients
1. **Nombre de clients** : affichage du total (`Client::compter()`).
2. **Liste alphabétique** : affichage des clients triés par nom puis prénom (`Client::afficherParOrdreAlphabetique()`).

### Commandes
1. **Chiffre d’affaires total** : somme des montants des commandes non annulées (`Commande::chiffreAffairesTotal()`).
2. **Commandes par client** : liste des commandes pour un ID client donné (`Commande::commandesParClient()`).

---

## Contraintes respectées
- Une seule connexion à la BD.
- SGBD Oracle, requêtes préparées.
- Requêtes dans les classes C++ (Client, Commande), aucune requête derrière un bouton.
- GUI avec TabWidget, pas de dialogs pour ces métiers.
- Contrôles de saisie en C++ (validation dans `Client::valider()`, contrôles dans les slots).
- Intégrité (clé primaire/étrangère COMMANDE.ID_CLIENT → CLIENT.ID_CLIENT).
