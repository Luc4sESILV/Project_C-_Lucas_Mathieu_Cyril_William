# Options Pricing — C++ / Visual Studio

Projet C++ de pricing d'options européennes, digitales, américaines et asiatiques, avec arbres binomiaux CRR, Black-Scholes et simulations Monte-Carlo.

## Guide de lancement

1. Récupérer le dossier "OptionsPricing_VisualStudio_Complete_FINAL"
2. Ouvrir `C___Project_Options_Pricing.slnx` dans visual studio
3. Sélectionner `Debug | x64`.
4. Compiler avec `Ctrl+Maj+B`.
5. Exécuter sans débogage avec `Ctrl+F5`.

Le projet nécessite la charge de travail **Développement Desktop en C++** et un toolset MSVC installé.

## Menu

- `1` : démonstration pricing (Black-Scholes, CRR, options américaines, Monte-Carlo et options asiatiques).
- `2` : démonstration de cohérence financière (relations de pricing et contrôles Monte-Carlo).
- `3` : exécution de l'ensemble des tests unitaires.
- `0` : quitter.

## Documentation détaillée

- [README_TESTS.md](README_TESTS.md) — description des tests unitaires et de leur exécution.
- [README_DEMOS.md](README_DEMOS.md) — contenu des deux démonstrations et interprétation des sorties.
- [COMPARISON_REPORT.md](COMPARISON_REPORT.md) — comparaison des fichiers sources des archives d'origine.

Les tests Monte-Carlo et asiatiques sont intégrés aux modules unitaires existants. Les démonstrations Monte-Carlo sont intégrées aux démonstrations pricing et cohérence : aucun menu autonome supplémentaire n'est ajouté.
