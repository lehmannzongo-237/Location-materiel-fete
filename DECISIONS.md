# Décisions

## Semaine 1

### 1. Une classe par fichier pour le modèle
- **Problème** : comment organiser le code du modèle ?
- **Options** : (1) peu de gros fichiers qui regroupent plusieurs classes ;
  (2) un fichier d'en-tête et un fichier source par classe.
- **Choix** : un fichier par classe (Article, ArticleUnite, ArticleLot,
  ArticleConsommable, Reservation, Planning...).
- **Raison** : chaque fichier a une seule responsabilité, et à deux nous
  pouvons nous répartir les fichiers sans nous gêner. Les classes dont nous
  n'avons pas besoin cette semaine (Caution, Retour, Sauvegarde, Statistiques)
  restent vides, et nous les remplirons aux jalons suivants.


# Décision : Planning expose des accesseurs en lecture pour l'écran

## semaine 2

- **Contexte** : le module Ecran doit afficher de vraies données (articles, stocks)
 sans modifier le modèle.
- **Décision** : Planning fournit des accesseurs en lecture seule (liste des articles, noms, stocks)
  et une fonction occupationDuMois pour l'histogramme.
- **Raison** : l'écran ne dépend que de ces appels, donc le modèle reste testable en console sans fenêtre.
