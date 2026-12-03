#include <iostream>
#include <vector>
#include <cstdlib>
#include <algorithm>

using namespace std;

struct Consegna {
    int partenza;
    int arrivo;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, P;
    if (!(cin >> N >> M >> P)) {
        return 0;
    }

    vector<int> U(M), V(M), degree(N, 0);
    for (int e = 0; e < M; ++e) {
        cin >> U[e] >> V[e];
        ++degree[U[e]];
        ++degree[V[e]];
    }

    vector<Consegna> consegne(P);
    for (Consegna& c : consegne) {
        cin >> c.partenza >> c.arrivo;
    }

    vector<int> offset(N + 1, 0);
    for (int v = 0; v < N; ++v) {
        offset[v + 1] = offset[v] + degree[v];
    }
    vector<int> cursor = offset;
    vector<int> adjacent(2 * M), adjacentEdge(2 * M);
    for (int e = 0; e < M; ++e) {
        int pos = cursor[U[e]]++;
        adjacent[pos] = V[e];
        adjacentEdge[pos] = e;
        pos = cursor[V[e]]++;
        adjacent[pos] = U[e];
        adjacentEdge[pos] = e;
    }

    vector<int> tin(N, -1), low(N), parent(N, -1), parentEdge(N, -1);
    vector<int> nextArc(N), stack;
    vector<char> isBridge(M, false);
    int timer = 0;

    for (int root = 0; root < N; ++root) {
        if (tin[root] != -1) {
            continue;
        }
        tin[root] = low[root] = timer++;
        nextArc[root] = offset[root];
        stack.push_back(root);

        while (!stack.empty()) {
            int v = stack.back();
            if (nextArc[v] < offset[v + 1]) {
                int pos = nextArc[v]++;
                int to = adjacent[pos];
                int edge = adjacentEdge[pos];
                if (edge == parentEdge[v]) {
                    continue;
                }
                if (tin[to] == -1) {
                    parent[to] = v;
                    parentEdge[to] = edge;
                    tin[to] = low[to] = timer++;
                    nextArc[to] = offset[to];
                    stack.push_back(to);
                } else {
                    low[v] = min(low[v], tin[to]);
                }
            } else {
                stack.pop_back();
                if (parent[v] != -1) {
                    int p = parent[v];
                    if (low[v] > tin[p]) {
                        isBridge[parentEdge[v]] = true;
                    }
                    low[p] = min(low[p], low[v]);
                }
            }
        }
    }

    vector<int> component(N, -1), visitStack;
    int componentCount = 0;
    for (int start = 0; start < N; ++start) {
        if (component[start] != -1) {
            continue;
        }
        component[start] = componentCount;
        visitStack.push_back(start);
        while (!visitStack.empty()) {
            int v = visitStack.back();
            visitStack.pop_back();
            for (int pos = offset[v]; pos < offset[v + 1]; ++pos) {
                int to = adjacent[pos];
                int edge = adjacentEdge[pos];
                if (!isBridge[edge] && component[to] == -1) {
                    component[to] = componentCount;
                    visitStack.push_back(to);
                }
            }
        }
        ++componentCount;
    }

    vector<int> treeDegree(componentCount, 0);
    for (int e = 0; e < M; ++e) {
        if (isBridge[e]) {
            ++treeDegree[component[U[e]]];
            ++treeDegree[component[V[e]]];
        }
    }

    vector<int> treeOffset(componentCount + 1, 0);
    for (int c = 0; c < componentCount; ++c) {
        treeOffset[c + 1] = treeOffset[c] + treeDegree[c];
    }
    vector<int> treeCursor = treeOffset;
    int bridgeCount = treeOffset[componentCount] / 2;
    vector<int> treeAdjacent(2 * bridgeCount), treeEdge(2 * bridgeCount);
    for (int e = 0; e < M; ++e) {
        if (isBridge[e]) {
            int a = component[U[e]];
            int b = component[V[e]];
            int pos = treeCursor[a]++;
            treeAdjacent[pos] = b;
            treeEdge[pos] = e;
            pos = treeCursor[b]++;
            treeAdjacent[pos] = a;
            treeEdge[pos] = e;
        }
    }

    vector<int> treeParent(componentCount, -1), parentBridge(componentCount, -1);
    vector<int> depth(componentCount, 0), order;
    order.reserve(componentCount);
    treeParent[0] = 0;
    visitStack.push_back(0);
    while (!visitStack.empty()) {
        int v = visitStack.back();
        visitStack.pop_back();
        order.push_back(v);
        for (int pos = treeOffset[v]; pos < treeOffset[v + 1]; ++pos) {
            int to = treeAdjacent[pos];
            if (to == treeParent[v]) {
                continue;
            }
            treeParent[to] = v;
            parentBridge[to] = treeEdge[pos];
            depth[to] = depth[v] + 1;
            visitStack.push_back(to);
        }
    }

    int log = 1;
    while ((1 << log) <= componentCount) {
        ++log;
    }
    vector<int> ancestors(static_cast<size_t>(log) * componentCount);
    for (int v = 0; v < componentCount; ++v) {
        ancestors[v] = treeParent[v];
    }
    for (int k = 1; k < log; ++k) {
        size_t current = static_cast<size_t>(k) * componentCount;
        size_t previous = static_cast<size_t>(k - 1) * componentCount;
        for (int v = 0; v < componentCount; ++v) {
            ancestors[current + v] = ancestors[previous + ancestors[previous + v]];
        }
    }

    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) {
            swap(a, b);
        }
        int difference = depth[a] - depth[b];
        for (int k = 0; k < log; ++k) {
            if (difference & (1 << k)) {
                a = ancestors[static_cast<size_t>(k) * componentCount + a];
            }
        }
        if (a == b) {
            return a;
        }
        for (int k = log - 1; k >= 0; --k) {
            int ancestorA = ancestors[static_cast<size_t>(k) * componentCount + a];
            int ancestorB = ancestors[static_cast<size_t>(k) * componentCount + b];
            if (ancestorA != ancestorB) {
                a = ancestorA;
                b = ancestorB;
            }
        }
        return treeParent[a];
    };

    vector<long long> pathCount(componentCount, 0), direction(componentCount, 0);
    for (const Consegna& c : consegne) {
        int from = component[c.partenza];
        int to = component[c.arrivo];
        int common = lca(from, to);
        ++pathCount[from];
        ++pathCount[to];
        pathCount[common] -= 2;
        ++direction[from];
        --direction[to];
    }

    vector<pair<int, int>> requiredDirections;
    for (int i = static_cast<int>(order.size()) - 1; i > 0; --i) {
        int v = order[i];
        int p = treeParent[v];
        long long used = pathCount[v];
        long long flow = direction[v];
        int edge = parentBridge[v];

        if (used > 0 && llabs(flow) != used) {
            cout << "0\n" << U[edge] << ' ' << V[edge] << '\n';
            return 0;
        }
        if (used > 0) {
            if (flow > 0) {
                if (component[U[edge]] == v) {
                    requiredDirections.emplace_back(U[edge], V[edge]);
                } else {
                    requiredDirections.emplace_back(V[edge], U[edge]);
                }
            } else {
                if (component[U[edge]] == p) {
                    requiredDirections.emplace_back(U[edge], V[edge]);
                } else {
                    requiredDirections.emplace_back(V[edge], U[edge]);
                }
            }
        }
        pathCount[p] += used;
        direction[p] += flow;
    }

    cout << "1\n" << requiredDirections.size() << '\n';
    for (const pair<int, int>& edgeDirection : requiredDirections) {
        cout << edgeDirection.first << ' ' << edgeDirection.second << '\n';
    }
    return 0;
}
