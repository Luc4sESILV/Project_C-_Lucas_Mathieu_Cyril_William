#pragma once

#include <cstddef>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// Arbre binomial recombinant : le niveau n contient n+1 noeuds (i = 0..n).
template <typename T>
class BinaryTree {
public:
    BinaryTree()
        : _depth(0)
    {
        setDepth(0);
    }

    void setDepth(int depth)
    {
        if (depth < 0) {
            throw std::invalid_argument("BinaryTree: depth must be nonnegative");
        }
        _depth = depth;
        _tree.resize(depth + 1);
        for (int n = 0; n <= depth; ++n) {
            _tree[n].resize(n + 1);
        }
    }

    void setNode(int n, int i, T value)
    {
        checkIndex(n, i);
        _tree[n][i] = value;
    }

    T getNode(int n, int i) const
    {
        checkIndex(n, i);
        return _tree[n][i];
    }

    // Affiche d'abord les valeurs niveau par niveau, puis sous forme de pyramide.
    void display() const
    {
        // 1) Liste des valeurs
        for (int n = 0; n <= _depth; ++n) {
            for (int i = 0; i <= n; ++i) {
                std::cout << _tree[n][i];
                if (i < n) {
                    std::cout << " ";
                }
            }
            std::cout << "\n";
        }
        std::cout << "\n";

        // 2) Pyramide
        std::vector<std::vector<std::string> > text(_depth + 1);
        int w = 1;
        for (int n = 0; n <= _depth; ++n) {
            for (int i = 0; i <= n; ++i) {
                std::ostringstream oss;
                oss << _tree[n][i];
                text[n].push_back(oss.str());
                int len = static_cast<int>(text[n].back().size());
                if (len > w) {
                    w = len;
                }
            }
        }

        int half = (w + 3) / 2;
        int width = _depth * 2 * half + w;

        for (int n = 0; n <= _depth; ++n) {
            std::string line(width, ' ');
            for (int i = 0; i <= n; ++i) {
                int left = (_depth - n) * half + 2 * half * i;
                int pad = (w - static_cast<int>(text[n][i].size())) / 2;
                line.replace(left + pad, text[n][i].size(), text[n][i]);
            }
            std::cout << rtrim(line) << "\n";

            if (n < _depth) {
                std::string slashes(width, ' ');
                for (int i = 0; i <= n; ++i) {
                    int center = (_depth - n) * half + 2 * half * i + w / 2;
                    slashes[center - 1] = '/';
                    slashes[center + 1] = '\\';
                }
                std::cout << rtrim(slashes) << "\n";
            }
        }
    }

private:
    int _depth;
    std::vector<std::vector<T> > _tree;

    void checkIndex(int n, int i) const
    {
        if (n < 0 || n > _depth || i < 0 || i > n) {
            throw std::out_of_range("BinaryTree: invalid node index");
        }
    }

    static std::string rtrim(const std::string& s)
    {
        std::size_t end = s.find_last_not_of(' ');
        if (end == std::string::npos) {
            return "";
        }
        return s.substr(0, end + 1);
    }
};
