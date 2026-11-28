#include "testlib.h"

#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

const ll INF = LLONG_MAX;

int n, k;
vector<vector<pair<int, int>>> adj;

ll maxDistance(const vector<int>& parks) {
    vector<ll> dist(n + 1, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    for (int p : parks) {
        dist[p] = 0;
        pq.push({0, p});
    }
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }
    ll res = 0;
    for (int v = 1; v <= n; v++) res = max(res, dist[v]);
    return res;
}

vector<int> readParks(InStream& stream, TResult bad, const char* who) {
    vector<int> parks(k);
    vector<char> used(n + 1, 0);
    for (int i = 0; i < k; i++) {
        if (stream.seekEof()) stream.quitf(bad, "%s: expected %d nodes, found only %d", who, k, i);
        parks[i] = stream.readInt(1, n, format("parks[%d]", i + 1).c_str());
        if (used[parks[i]]) stream.quitf(bad, "%s: node %d appears more than once", who, parks[i]);
        used[parks[i]] = 1;
    }
    if (!stream.seekEof()) stream.quitf(bad, "%s: extra tokens after %d nodes", who, k);
    return parks;
}

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    n = inf.readInt();
    k = inf.readInt();
    adj.assign(n + 1, {});
    for (int i = 0; i < n - 1; i++) {
        int a = inf.readInt();
        int b = inf.readInt();
        int w = inf.readInt();
        adj[a].push_back({b, w});
        adj[b].push_back({a, w});
    }

    ll juryD = ans.readLong();
    vector<int> juryParks = readParks(ans, _fail, "jury");
    ll juryReal = maxDistance(juryParks);
    if (juryReal != juryD)
        quitf(_fail, "jury claims %lld but its set gives %lld", juryD, juryReal);

    ll partD = ouf.readLong();
    vector<int> partParks = readParks(ouf, _wa, "participant");
    ll partReal = maxDistance(partParks);

    if (partReal != partD)
        quitf(_wa, "participant claims %lld but its set gives %lld", partD, partReal);
    if (partD < juryD)
        quitf(_fail, "participant found %lld, better than jury %lld", partD, juryD);
    if (partD > juryD)
        quitf(_wa, "participant answer %lld is not optimal, expected %lld", partD, juryD);

    quitf(_ok, "n = %d, k = %d, answer = %lld", n, k, partD);
}
