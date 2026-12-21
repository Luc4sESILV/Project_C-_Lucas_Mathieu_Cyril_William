# Rapport de comparaison GitHub / Visual Studio

## Methode

Comparaison octet par octet des fichiers `.cpp` et `.h` presents dans les deux archives,
en faisant correspondre les fichiers par leur nom. La version de référence retenue pour
la solution consolidée est celle de l'archive **Solution_VisualStudio_Complete(2).zip**,
conformément à la demande de repartir de la solution Visual Studio complète.

## Résultat

- Fichiers `.cpp` / `.h` dans l'archive GitHub : 37
- Fichiers `.cpp` / `.h` dans l'archive Visual Studio : 48
- Fichiers de même nom comparables : 36
- Fichiers divergents (contenu différent) : 22
- Fichiers identiques : 14
- Fichiers présents uniquement dans GitHub : 1
- Fichiers présents uniquement dans Visual Studio : 12

## Fichiers divergents

Pour chacun de ces fichiers, le contenu de la solution Visual Studio a été conservé dans
l'archive consolidée. Il faut donc mettre sur GitHub la version Visual Studio de ces fichiers
si l'objectif est d'aligner GitHub sur la solution complète.

- `AmericanOption.h`
- `AsianOption.cpp`
- `AsianOption.h`
- `CRRPricer.cpp`
- `CRRPricer.h`
- `CallOption.cpp`
- `CallOption.h`
- `EuropeanDigitalCallOption.cpp`
- `EuropeanDigitalCallOption.h`
- `EuropeanDigitalOption.cpp`
- `EuropeanDigitalOption.h`
- `EuropeanDigitalPutOption.cpp`
- `EuropeanDigitalPutOption.h`
- `EuropeanVanillaOption.cpp`
- `EuropeanVanillaOption.h`
- `MT.cpp`
- `MT.h`
- `Option.cpp`
- `Option.h`
- `OptionType.h`
- `PutOption.cpp`
- `PutOption.h`

## Fichiers identiques

- `AmericanCallOption.cpp`
- `AmericanCallOption.h`
- `AmericanOption.cpp`
- `AmericanPutOption.cpp`
- `AmericanPutOption.h`
- `AsianCallOption.cpp`
- `AsianCallOption.h`
- `AsianPutOption.cpp`
- `AsianPutOption.h`
- `BinaryTree.h`
- `BlackScholesMCPricer.cpp`
- `BlackScholesMCPricer.h`
- `BlackScholesPricer.cpp`
- `BlackScholesPricer.h`

## Fichiers présents uniquement dans GitHub

- `Project_C++_Lucas_Mathieu_Cyril_William.cpp`

## Fichiers présents uniquement dans Visual Studio

- `Demo_Coherence.cpp`
- `Demo_Pricing.cpp`
- `Demos.h`
- `TestUtils.cpp`
- `TestUtils.h`
- `Test_American.cpp`
- `Test_BinaryTree.cpp`
- `Test_BlackScholes.cpp`
- `Test_CRRPricer.cpp`
- `Test_Options.cpp`
- `Tests.h`
- `main.cpp`

## Vérification

La solution consolidée a été compilée avec GCC en C++17 (`-Wall -Wextra -pedantic`). L'ensemble des tests automatisés a ensuite été exécuté : **357/357 tests réussis**. La compilation dans Visual Studio n'a pas été exécutée dans cet environnement.
