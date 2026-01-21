#pragma once
#include <vector>
#include <stack>
#include <algorithm>

class BombeGraph {
public:
    int n;
    std::vector<std::vector<int>> adj, adjT; // прямой и транспонированный граф

    BombeGraph(int vertices);
    void addEdge(int u, int v);
    std::vector<std::vector<int>> getSCC() const; // Добавили const

private:
    void fillOrder(int v, std::vector<bool>& visited, std::stack<int>& stack) const;
    void DFS(int v, std::vector<bool>& visited, std::vector<int>& component) const;
};