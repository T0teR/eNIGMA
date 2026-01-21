#include "BombeGraph.h"

BombeGraph::BombeGraph(int vertices) : n(vertices), adj(vertices), adjT(vertices) {}

void BombeGraph::addEdge(int u, int v) {
    adj[u].push_back(v);
    adjT[v].push_back(u);
}

void BombeGraph::fillOrder(int v, std::vector<bool>& visited, std::stack<int>& stack) const {
    visited[v] = true;
    for (int u : adj[v]) {
        if (!visited[u]) fillOrder(u, visited, stack);
    }
    stack.push(v);
}

void BombeGraph::DFS(int v, std::vector<bool>& visited, std::vector<int>& component) const {
    visited[v] = true;
    component.push_back(v);
    for (int u : adjT[v]) {
        if (!visited[u]) DFS(u, visited, component);
    }
}

std::vector<std::vector<int>> BombeGraph::getSCC() const {
    std::stack<int> stack;
    std::vector<bool> visited(n, false);

    for (int i = 0; i < n; ++i) {
        if (!visited[i]) fillOrder(i, visited, stack);
    }

    std::fill(visited.begin(), visited.end(), false);
    std::vector<std::vector<int>> scc;

    while (!stack.empty()) {
        int v = stack.top(); stack.pop();
        if (!visited[v]) {
            std::vector<int> component;
            DFS(v, visited, component);
            scc.push_back(component);
        }
    }
    return scc;
}