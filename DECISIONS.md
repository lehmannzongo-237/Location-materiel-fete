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


## Semaine 3

### Retenir le retard et la casse sur la caution
- **Problème** : que faire de la caution quand le matériel revient en
  retard ou abîmé ? Il fallait une règle de calcul précise, vérifiable
  par le test console.
- **Options** : (1) une pénalité fixe quel que soit le retard ;
  (2) une pénalité par jour de retard, plus le montant de la casse ;
  (3) rendre toute la caution et gérer les retenues à la main.
- **Choix** : l'option 2. Retenue = jours de retard x pénalité par jour
  + casse. Caution rendue = caution - retenue, sans jamais descendre
  sous zéro.
- **Raison** : un retard de deux jours ne doit pas coûter autant qu'un
  retard de dix jours. La règle est dans le modèle (Planning::
  enregistrerRetour, avec les fonctions de Caution.h), et non dans
  l'écran, donc elle est testée par le test console sans fenêtre.

### Garder une seule occupationDuMois après la fusion
- **Problème** : ma binôme et moi avions écrit la même fonction, avec la
  même signature, ce qui a causé un conflit dans Planning.h.
- **Options** : (1) garder sa version, écrite dans le .h ; (2) garder la
  mienne, dans le .cpp ; (3) garder les deux sous des noms différents.
- **Choix** : garder la mienne et la fonction article(index) de ma
  binôme.
- **Raison** : la signature est identique, donc son écran continue de
  fonctionner ; la mienne est déjà couverte par le test console ; deux
  fonctions identiques auraient dupliqué le code.





