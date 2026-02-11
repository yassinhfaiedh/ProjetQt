Oracle - Auto-incrément ID_COMMANDE
====================================
Exécutez le fichier commande_auto_id.sql dans SQL*Plus ou SQL Developer
(sous le schéma SYSTEM ou celui qui possède la table COMMANDE).

Cela crée la séquence COMMANDE_SEQ et le trigger COMMANDE_TRG pour
générer automatiquement les IDs au format CMD000001, CMD000002, etc.

Sans ce script, l'ajout d'une commande (sans saisie d'ID) échouera.
