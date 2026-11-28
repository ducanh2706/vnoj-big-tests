#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;

// Scoring (COCI): first line t must equal the optimum. If t is right but the
// order on the second line is wrong (missing, malformed, not two permutations,
// extra tokens, or its walk length is not t), the test gets 30%.

const int LOG = 19;  // 2^19 > 3e5

int n, m;
vector<int> restLoc, shopLoc, depthOf;
vector<array<int, LOG>> up;

void buildTree() {
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int x = inf.readInt(), y = inf.readInt();
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    depthOf.assign(n + 1, -1);
    up.assign(n + 1, array<int, LOG>());
    vector<int> st = {1};
    depthOf[1] = 0;
    up[1].fill(1);
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        for (int v : adj[u])
            if (depthOf[v] < 0) {
                depthOf[v] = depthOf[u] + 1;
                up[v][0] = u;
                for (int k = 1; k < LOG; k++) up[v][k] = up[up[v][k - 1]][k - 1];
                st.push_back(v);
            }
    }
}

long long dist(int u, int v) {
    int a = u, b = v;
    if (depthOf[a] < depthOf[b]) swap(a, b);
    int diff = depthOf[a] - depthOf[b];
    for (int k = 0; k < LOG; k++)
        if (diff >> k & 1) a = up[a][k];
    if (a != b) {
        for (int k = LOG - 1; k >= 0; k--)
            if (up[a][k] != up[b][k]) a = up[a][k], b = up[b][k];
        a = up[a][0];
    }
    return (long long)depthOf[u] + depthOf[v] - 2LL * depthOf[a];
}

// Walk length of order (2m indices, already checked to be two permutations).
long long walkLength(const vector<int>& ord) {
    long long total = 0;
    int cur = 1;
    for (int i = 0; i < 2 * m; i++) {
        int loc = (i % 2 == 0) ? restLoc[ord[i]] : shopLoc[ord[i]];
        total += dist(cur, loc);
        cur = loc;
    }
    return total + dist(cur, 1);
}

string readOrderTokens(InStream& in, vector<int>& ord);

// Reads the order from the stream. Returns "" if it is two valid
// permutations with no extra tokens, else a reason. Always consumes the
// whole stream, so testlib does not turn a 30% verdict into "extra data".
string readOrder(InStream& in, vector<int>& ord) {
    string err = readOrderTokens(in, ord);
    while (!in.seekEof()) in.readToken();
    return err;
}

string readOrderTokens(InStream& in, vector<int>& ord) {
    ord.assign(2 * m, 0);
    vector<char> seenR(m + 1, 0), seenS(m + 1, 0);
    for (int i = 0; i < 2 * m; i++) {
        if (in.seekEof()) return format("expected %d indices, found %d", 2 * m, i);
        string tok = in.readToken();
        bool good = !tok.empty() && tok.size() <= 7 && tok[0] != '0';
        for (char c : tok) good = good && isdigit((unsigned char)c);
        int val = good ? stoi(tok) : 0;
        if (!good || val < 1 || val > m)
            return format("index %d is \"%s\", expected an integer in [1, %d]", i + 1,
                          compress(tok).c_str(), m);
        vector<char>& seen = (i % 2 == 0) ? seenR : seenS;
        if (seen[val])
            return format("%s %d appears twice", i % 2 == 0 ? "restaurant" : "pastry shop", val);
        seen[val] = 1;
        ord[i] = val;
    }
    if (!in.seekEof()) return "extra tokens after the order";
    return "";
}

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    n = inf.readInt();
    m = inf.readInt();
    restLoc.assign(m + 1, 0);
    shopLoc.assign(m + 1, 0);
    for (int i = 1; i <= m; i++) restLoc[i] = inf.readInt();
    for (int i = 1; i <= m; i++) shopLoc[i] = inf.readInt();
    buildTree();

    long long juryT = ans.readLong();
    vector<int> juryOrd;
    string juryErr = readOrder(ans, juryOrd);
    if (!juryErr.empty()) quitf(_fail, "jury order invalid: %s", juryErr.c_str());
    if (walkLength(juryOrd) != juryT)
        quitf(_fail, "jury order has length %lld, jury t = %lld", walkLength(juryOrd), juryT);

    long long t = ouf.readLong();
    vector<int> ord;
    string err = readOrder(ouf, ord);
    long long len = err.empty() ? walkLength(ord) : -1;

    if (err.empty() && len < juryT)
        quitf(_fail, "contestant order has length %lld < jury %lld", len, juryT);
    if (t != juryT) quitf(_wa, "t = %lld, expected %lld", t, juryT);
    if (!err.empty()) quitp(0.3, "t correct, order wrong: %s", err.c_str());
    if (len != t) quitp(0.3, "t correct, order has length %lld instead of %lld", len, t);
    quitf(_ok, "t = %lld", t);
}
