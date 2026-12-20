# Tests unitaires — Options Pricing

Ce document décrit les tests unitaires du projet. Tous les tests sont regroupés derrière une seule entrée du menu : **3. Tous les tests unitaires**. Il n'existe pas de menu séparé pour les tests Monte-Carlo ou les options asiatiques.

## Lancer l'ensemble des tests

1. Ouvrir `C___Project_Options_Pricing.slnx` dans Visual Studio.
2. Sélectionner la configuration `Debug` et la plateforme `x64`.
3. Compiler avec **Build > Build Solution** (`Ctrl+Maj+B`).
4. Exécuter le programme (`Ctrl+F5`).
5. Saisir `3` dans le menu.

Le programme affiche le résultat par section, puis un bilan global `BILAN : réussis / total tests réussis`.

## Organisation et contenu

Les tests utilisent la mini-bibliothèque interne `TestUtils.h/.cpp` : `check`, `checkClose`, `CHECK_THROWS` et `CHECK_NO_THROW`. Aucune dépendance de test externe n'est nécessaire.

| Fichier | Couverture |
|---|---|
| `Test_Options.cpp` | Payoffs des calls, puts, options digitales et américaines ; échéances ; types d'options ; polymorphisme ; validation des paramètres ; payoffs des calls/puts asiatiques sur moyenne arithmétique ; dates d'observation strictement croissantes ; validation de la taille des trajectoires. |
| `Test_BlackScholes.cpp` | Prix et deltas de référence ; parité call-put ; relations d'absence d'arbitrage ; sensibilités ; cas limites et paramètres ; pricer Monte-Carlo : actualisation, intervalle de confiance, génération incrémentale, validations, rejet des options américaines, comparaison statistique avec Black-Scholes et pricing d'options asiatiques. |
| `Test_BinaryTree.cpp` | Construction, profondeur, accès aux nœuds et comportement de l'arbre binaire. |
| `Test_CRRPricer.cpp` | Récurrence arrière, formule fermée, probabilités risque-neutre, parité, cohérence financière et validation du pricer CRR. |
| `Test_American.cpp` | Prix des options américaines, comparaison aux européennes, exercice anticipé et restrictions d'utilisation. |

## Tests Monte-Carlo

Ils sont intégrés dans `Test_BlackScholes.cpp` et exécutés automatiquement avec le reste de la suite. Ils vérifient notamment :

- qu'un payoff constant est correctement actualisé ;
- que plusieurs appels à `generate()` cumulent le nombre de trajectoires ;
- que le prix et l'intervalle de confiance ne sont pas accessibles avant simulation ;
- que les paramètres invalides sont rejetés ;
- que le prix Black-Scholes se situe dans l'intervalle de confiance Monte-Carlo du call européen ;
- que les prix simulés des options asiatiques sont positifs et cohérents avec les bornes attendues.

Les tests de convergence Monte-Carlo sont statistiques : contrairement aux tests déterministes, ils reposent sur des trajectoires aléatoires et un intervalle de confiance à 95 %.

## Résultat de vérification de cette livraison

La suite complète a été compilée avec GCC en C++17 et exécutée dans l'environnement de préparation : **360 tests réussis sur 360**. Ce résultat valide la compilation GCC ; il ne constitue pas une compilation exécutée avec MSVC sur le poste Visual Studio de l'utilisateur.
