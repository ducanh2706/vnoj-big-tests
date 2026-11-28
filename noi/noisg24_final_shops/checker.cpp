#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll INF = LLONG_MAX / 4;

int n, m;
vector<int> head, adjTo;
vector<ll> adjW;

// Multi-source Dijkstra from every city whose shop is `type`.
vector<ll> nearest(const string &s, char type) {
    vector<ll> dist(n, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    for (int i = 0; i < n; i++)
        if (s[i] == type) {
            dist[i] = 0;
            pq.push({0, i});
        }
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u]) continue;
        for (int e = head[u]; e < head[u + 1]; e++) {
            int v = adjTo[e];
            ll nd = d + adjW[e];
            if (nd < dist[v]) {
                dist[v] = nd;
                pq.push({nd, v});
            }
        }
    }
    return dist;
}

int main(int argc, char *argv[]) {
    registerTestlibCmd(argc, argv);

    n = inf.readInt();
    m = inf.readInt();
    vector<int> eu(m), ev(m), ew(m);
    head.assign(n + 2, 0);
    for (int i = 0; i < m; i++) {
        eu[i] = inf.readInt() - 1;
        ev[i] = inf.readInt() - 1;
        ew[i] = inf.readInt();
        head[eu[i] + 1]++;
        head[ev[i] + 1]++;
    }
    for (int i = 0; i < n; i++) head[i + 1] += head[i];
    adjTo.resize(2 * m);
    adjW.resize(2 * m);
    {
        vector<int> pos(head.begin(), head.begin() + n);
        for (int i = 0; i < m; i++) {
            adjTo[pos[eu[i]]] = ev[i];
            adjW[pos[eu[i]]++] = ew[i];
            adjTo[pos[ev[i]]] = eu[i];
            adjW[pos[ev[i]]++] = ew[i];
        }
    }

    ll juryValue = ans.readLong();

    ll claimed = ouf.readLong(0LL, LLONG_MAX, "maximum inconvenience");
    string s = ouf.readToken();
    if ((int)s.size() != n)
        quitf(_wa, "string has length %d, expected %d", (int)s.size(), n);
    bool hasB = false, hasD = false;
    for (int i = 0; i < n; i++) {
        if (s[i] == 'B') hasB = true;
        else if (s[i] == 'D') hasD = true;
        else quitf(_wa, "character %d of the string is not 'B' or 'D'", i + 1);
    }
    if (!ouf.seekEof()) quitf(_wa, "extra tokens after the string");
    if (!hasB || !hasD)
        quitf(_wa, "string has no '%c' shop, so the inconvenience is infinite", hasB ? 'D' : 'B');

    vector<ll> distB = nearest(s, 'B');
    vector<ll> distD = nearest(s, 'D');
    ll actual = 0;
    for (int i = 0; i < n; i++) actual = max(actual, max(distB[i], distD[i]));

    if (actual != claimed)
        quitf(_wa, "claimed %lld but the string gives %lld", claimed, actual);
    if (actual < juryValue)
        quitf(_fail, "participant found %lld, better than jury %lld", actual, juryValue);
    if (actual > juryValue)
        quitf(_wa, "expected %lld, found %lld", juryValue, actual);
    quitf(_ok, "maximum inconvenience %lld", actual);
}
