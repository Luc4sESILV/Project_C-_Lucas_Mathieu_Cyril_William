# Démonstrations — Options Pricing

Les démonstrations sont accessibles depuis le menu principal. Le pricing Monte-Carlo est intégré à la démonstration de pricing ; la cohérence Monte-Carlo est intégrée à la démonstration de cohérence financière. Il n'y a pas de menu autonome pour une démo Monte-Carlo.

## Lancer les démonstrations

1. Ouvrir `C___Project_Options_Pricing.slnx` dans Visual Studio.
2. Sélectionner `Debug | x64`, compiler (`Ctrl+Maj+B`), puis lancer sans débogage (`Ctrl+F5`).
3. Choisir `1` ou `2` dans le menu.

## 1. Démonstration pricing — `Demo_Pricing.cpp`

Cette démonstration rassemble les méthodes de pricing et leurs comparaisons :

1. **Arbres binaires** : arbre du sous-jacent, arbre des valeurs d'une option et politique d'exercice d'un put américain.
2. **Options européennes** : comparaison des prix Black-Scholes fermés, CRR par récurrence arrière et CRR par formule fermée, pour calls, puts et options digitales.
3. **Options américaines** : comparaison aux options européennes correspondantes et prime d'exercice anticipé.
4. **Convergence CRR** : évolution des prix de l'arbre lorsque le nombre de pas augmente.
5. **Exercice anticipé** : illustration de la politique d'exercice d'options américaines.
6. **Delta** : comparaison du delta Black-Scholes au delta extrait du premier pas de l'arbre.
7. **Gestion des erreurs** : exemples de paramètres invalides et d'exceptions attendues.
8. **Coût de calcul** : temps de calcul de l'arbre selon sa profondeur.
9. **Monte-Carlo** : estimation des calls et puts européens et des calls et puts asiatiques à moyenne arithmétique. Pour chaque estimation, le programme affiche le prix simulé et son intervalle de confiance à 95 %. Les prix européens sont également comparés à leur référence Black-Scholes ; les options asiatiques n'ont pas de référence Black-Scholes fermée affichée.

Les simulations Monte-Carlo utilisent 200 000 trajectoires par option dans cette démonstration. Les résultats peuvent varier d'une exécution à l'autre.

## 2. Démonstration de cohérence financière — `Demo_Coherence.cpp`

Cette démonstration confronte les prix calculés à des identités et propriétés financières :

- parité call-put ;
- bornes d'absence d'arbitrage ;
- cohérence du delta avec une dérivée numérique ;
- propriété de martingale dans l'arbre CRR ;
- relations entre options digitales ;
- cohérence des options américaines et européennes ;
- sensibilité des prix au spot, au strike et à la maturité ;
- **cohérence Monte-Carlo** : comparaison des prix européens simulés à leurs prix Black-Scholes et vérification de l'inclusion de la référence analytique dans l'intervalle de confiance à 95 % ; estimation complémentaire d'un call asiatique et vérification de sa cohérence avec le call européen correspondant.

Les contrôles affichent automatiquement `[OK]` ou `[KO]`, puis un bilan global des vérifications. Les contrôles Monte-Carlo sont statistiques et peuvent, rarement, échouer par fluctuation d'échantillonnage.

## Fichiers

- `Demos.h` déclare les deux entrées de démonstration.
- `Demo_Pricing.cpp` contient la démonstration pricing, y compris Monte-Carlo.
- `Demo_Coherence.cpp` contient les contrôles de cohérence financière, y compris Monte-Carlo.
