# Décisions

## Semaine 1

### 1. Une classe par fichier pour le modèle
- **Problème** : comment organiser le code du modèle ?
- **Options** : (1) peu de gros fichiers qui regroupent plusieurs classes ;
  
### 2. un fichier d'en-tête et un fichier source par classe.
- **Choix** : un fichier par classe (Article, ArticleUnite, ArticleLot,
  ArticleConsommable, Reservation, Planning...).
- **Raison** : chaque fichier a une seule responsabilité, et à deux nous
  pouvons nous répartir les fichiers sans nous gêner. Les classes dont nous
  n'avons pas besoin cette semaine (Caution, Retour, Sauvegarde, Statistiques)
  restent vides, et nous les remplirons aux jalons suivants.



  ## Semaine 2 : Planning lisible par l'écran

### 1 : Planning expose des accesseurs en lecture seule
- **Contexte** : l'écran doit afficher de vraies données (noms et stocks des articles) sans pouvoir modifier le modèle.
- **Décision** : ajout de article(int index) dans Planning.h, qui renvoie un const Article* (ou nullptr si l'index n'existe pas). nombreArticles() existait déjà. Le nom et le stock se lisent avec nom() et stockTotal().
- **Raison** : l'écran ne dépend que de ces appels, et m_articles reste privé.

### 2 : occupationDuMois est dans Planning
- **Contexte** : l'histogramme (S3) a besoin de l'occupation de chaque jour du mois.
- **Décision** : occupationDuMois(a, premierJour, nbJours) appelle occupation jour par jour et renvoie un std::vector<int>.
- **Raison** : la logique reste dans le modèle, testable en console sans fenêtre. L'écran n'a plus qu'à dessiner les barres.

### 3 : l'écran est un projet Jenga séparé
- **Contexte** : la fenêtre utilise le kit NKCanvas, que la logique ne doit pas connaître.
- **Décision** : projet Ecran (dossier ecran/), qui dépend de Modele et du kit. Modele n'inclut rien du kit. Point de départ : la première fenêtre du cours Nkentseu.
- **Raison** : séparer la logique (testée en console) et l'affichage.
