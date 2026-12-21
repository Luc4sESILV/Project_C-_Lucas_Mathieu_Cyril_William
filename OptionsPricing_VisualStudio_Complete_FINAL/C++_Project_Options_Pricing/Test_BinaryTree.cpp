#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "BinaryTree.h"
#include "TestUtils.h"
#include "Tests.h"

namespace {

// Capture ce que display() ecrit sur la sortie standard.
template <typename T>
std::string captureDisplay(const BinaryTree<T>& tree)
{
    std::ostringstream out;
    std::ios::fmtflags savedFlags = std::cout.flags();   // format par defaut pendant la capture
    std::streamsize savedPrecision = std::cout.precision();
    std::cout.unsetf(std::ios::floatfield);
    std::cout.precision(6);
    std::streambuf* previous = std::cout.rdbuf(out.rdbuf());
    tree.display();
    std::cout.rdbuf(previous);
    std::cout.flags(savedFlags);
    std::cout.precision(savedPrecision);
    return out.str();
}

} // namespace

void runBinaryTreeTests()
{
    testSection("BinaryTree : stockage et acces");

    // Un arbre fraichement construit contient un seul noeud (profondeur 0), initialise a 0.
    BinaryTree<double> fresh;
    checkClose(fresh.getNode(0, 0), 0.0, 0.0, "Arbre par defaut : noeud (0,0) vaut 0");
    CHECK_THROWS(fresh.getNode(1, 0), std::out_of_range, "Arbre par defaut : profondeur 0, (1,0) invalide");

    // Remplissage complet puis relecture : valeur = 10 n + i
    BinaryTree<double> tree;
    tree.setDepth(5);
    for (int n = 0; n <= 5; ++n) {
        for (int i = 0; i <= n; ++i) {
            tree.setNode(n, i, 10.0 * n + i);
        }
    }
    bool allRead = true;
    for (int n = 0; n <= 5; ++n) {
        for (int i = 0; i <= n; ++i) {
            if (tree.getNode(n, i) != 10.0 * n + i) {
                allRead = false;
            }
        }
    }
    check(allRead, "Les 21 noeuds (n <= 5) sont relus a l'identique");

    tree.setNode(3, 2, -7.5);
    checkClose(tree.getNode(3, 2), -7.5, 0.0, "setNode ecrase la valeur precedente");
    checkClose(tree.getNode(3, 1), 31.0, 0.0, "setNode ne modifie pas les noeuds voisins");

    // Noeuds initialises a zero apres setDepth
    BinaryTree<double> zero;
    zero.setDepth(4);
    bool allZero = true;
    for (int n = 0; n <= 4; ++n) {
        for (int i = 0; i <= n; ++i) {
            if (zero.getNode(n, i) != 0.0) {
                allZero = false;
            }
        }
    }
    check(allZero, "Noeuds initialises a 0 apres setDepth");

    testSection("BinaryTree : redimensionnement");

    BinaryTree<double> resizable;
    resizable.setDepth(2);
    resizable.setNode(1, 1, 7.0);
    resizable.setNode(2, 2, 9.0);
    resizable.setDepth(4);
    checkClose(resizable.getNode(1, 1), 7.0, 0.0, "Agrandissement : valeurs existantes conservees");
    checkClose(resizable.getNode(2, 2), 9.0, 0.0, "Agrandissement : valeurs existantes conservees (niveau 2)");
    checkClose(resizable.getNode(4, 4), 0.0, 0.0, "Agrandissement : nouveaux noeuds accessibles (valent 0)");
    resizable.setDepth(1);
    checkClose(resizable.getNode(1, 1), 7.0, 0.0, "Reduction : valeurs conservees dans la nouvelle profondeur");
    CHECK_THROWS(resizable.getNode(2, 0), std::out_of_range, "Reduction : niveaux supprimes inaccessibles");
    CHECK_THROWS(resizable.setDepth(-1), std::invalid_argument, "setDepth(-1) refuse");

    testSection("BinaryTree : indices invalides");

    BinaryTree<double> small;
    small.setDepth(3);
    CHECK_THROWS(small.getNode(-1, 0), std::out_of_range, "getNode : n negatif");
    CHECK_THROWS(small.getNode(4, 0), std::out_of_range, "getNode : n > profondeur");
    CHECK_THROWS(small.getNode(2, 3), std::out_of_range, "getNode : i > n");
    CHECK_THROWS(small.getNode(2, -1), std::out_of_range, "getNode : i negatif");
    CHECK_THROWS(small.setNode(4, 0, 1.0), std::out_of_range, "setNode : n > profondeur");
    CHECK_THROWS(small.setNode(1, 2, 1.0), std::out_of_range, "setNode : i > n");
    CHECK_NO_THROW(small.getNode(3, 3), "getNode : dernier noeud (3,3) valide");
    CHECK_NO_THROW(small.setNode(0, 0, 1.0), "setNode : racine (0,0) valide");

    testSection("BinaryTree : autres types (bool, int)");

    BinaryTree<bool> flags;
    flags.setDepth(3);
    check(!flags.getNode(2, 1), "BinaryTree<bool> : valeur initiale false");
    flags.setNode(2, 1, true);
    check(flags.getNode(2, 1), "BinaryTree<bool> : setNode(true) / getNode");
    check(!flags.getNode(2, 0) && !flags.getNode(2, 2), "BinaryTree<bool> : noeuds voisins inchanges");

    BinaryTree<int> integers;
    integers.setDepth(2);
    integers.setNode(2, 2, 42);
    check(integers.getNode(2, 2) == 42, "BinaryTree<int> : setNode / getNode");

    testSection("BinaryTree : display()");

    BinaryTree<int> shown;
    shown.setDepth(2);
    shown.setNode(0, 0, 1);
    shown.setNode(1, 0, 2);
    shown.setNode(1, 1, 3);
    shown.setNode(2, 0, 4);
    shown.setNode(2, 1, 5);
    shown.setNode(2, 2, 6);
    std::string text = captureDisplay(shown);
    check(text.compare(0, 12, "1\n2 3\n4 5 6\n") == 0, "display() : liste des valeurs niveau par niveau");
    check(text.find('/') != std::string::npos && text.find('\\') != std::string::npos,
          "display() : pyramide avec branches / et \\");

    BinaryTree<double> single;
    single.setNode(0, 0, 3.5);
    std::string singleText = captureDisplay(single);
    check(singleText.compare(0, 4, "3.5\n") == 0, "display() : arbre de profondeur 0");

    BinaryTree<double> big;
    big.setDepth(10);
    for (int n = 0; n <= 10; ++n) {
        for (int i = 0; i <= n; ++i) {
            big.setNode(n, i, 20.0 * (n + i));
        }
    }
    std::string bigText = captureDisplay(big);
    check(!bigText.empty() && bigText.find("400") != std::string::npos, "display() : arbre de profondeur 10 (plus grande valeur 400 presente)");
}
