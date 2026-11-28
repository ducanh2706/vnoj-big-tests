#include "testlib.h"
#include <bits/stdc++.h>

using namespace std;

int n, m;
vector<int> adjStart, adjList, partnerOf;

bool isFriend(int u, int v) {
    return binary_search(adjList.begin() + adjStart[u], adjList.begin() + adjStart[u + 1], v);
}

void buildGraph() {
    n = inf.readInt();
    m = inf.readInt();
    int V = 2 * n;
    vector<pair<int, int>> edges;
    edges.reserve(2 * (size_t)m);
    for (int i = 0; i < m; i++) {
        int u = inf.readInt() - 1;
        int v = inf.readInt() - 1;
        if (u == v) continue;
        edges.push_back({u, v});
        edges.push_back({v, u});
    }
    sort(edges.begin(), edges.end());
    edges.erase(unique(edges.begin(), edges.end()), edges.end());
    adjStart.assign(V + 1, 0);
    for (auto &e : edges) adjStart[e.first + 1]++;
    for (int i = 0; i < V; i++) adjStart[i + 1] += adjStart[i];
    adjList.resize(edges.size());
    for (size_t i = 0; i < edges.size(); i++) adjList[i] = edges[i].second;

    partnerOf.assign(V, -1);
    vector<int> deg(V);
    queue<int> q;
    for (int i = 0; i < V; i++) {
        deg[i] = adjStart[i + 1] - adjStart[i];
        if (deg[i] == 1) q.push(i);
    }
    int matched = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (partnerOf[u] != -1 || deg[u] != 1) continue;
        int v = -1;
        for (int k = adjStart[u]; k < adjStart[u + 1]; k++)
            if (partnerOf[adjList[k]] == -1) v = adjList[k];
        if (v == -1) continue;
        partnerOf[u] = v;
        partnerOf[v] = u;
        matched += 2;
        for (int w : {u, v})
            for (int k = adjStart[w]; k < adjStart[w + 1]; k++) {
                int x = adjList[k];
                if (partnerOf[x] == -1 && --deg[x] == 1) q.push(x);
            }
    }
    if (matched != V) quitf(_fail, "could not recover the unique perfect matching (matched %d of %d)", matched, V);
}

int readAndCheck(InStream &stream, int juryK) {
    int V = 2 * n;
    int k = stream.readInt(1, V, "K");
    if (stream.mode == _output && k < juryK)
        stream.quitf(_wa, "K is not maximum: expected %d, found %d", juryK, k);
    vector<char> knows(V, 0);
    int prev = -1;
    for (int i = 0; i < k; i++) {
        int x = stream.readInt(1, V, format("a[%d]", i + 1)) - 1;
        if (knows[x]) stream.quitf(_wa, "a[%d] = %d already knows the story", i + 1, x + 1);
        if (prev != -1) {
            int p = partnerOf[prev];
            if (!knows[p] && x != p)
                stream.quitf(_wa, "a[%d] = %d must tell partner %d first, not %d", i, prev + 1, p + 1, x + 1);
            if (x != p && !isFriend(prev, x))
                stream.quitf(_wa, "a[%d] = %d and a[%d] = %d are not friends", i, prev + 1, i + 1, x + 1);
        }
        knows[x] = 1;
        prev = x;
    }
    if (!stream.seekEof()) stream.quitf(_wa, "extra tokens after the sequence");
    return k;
}

int main(int argc, char *argv[]) {
    registerTestlibCmd(argc, argv);
    buildGraph();
    int juryK = readAndCheck(ans, -1);
    int k = readAndCheck(ouf, juryK);
    if (k > juryK) quitf(_fail, "participant found a longer valid sequence: %d > %d", k, juryK);
    quitf(_ok, "K = %d", k);
}
