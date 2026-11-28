#include "testlib.h"

#include <bits/stdc++.h>

using namespace std;

const long long MOD = 1000000007LL;

bool parseResidue(const string& token, long long& value) {
    if (token.empty() || token.size() > 10) return false;
    for (char c : token)
        if (c < '0' || c > '9') return false;
    if (token.size() > 1 && token[0] == '0') return false;
    value = stoll(token);
    return value < MOD;
}

void halfCredit(const string& message) {
    while (!ouf.eof()) ouf.readChar();
    quitp(0.5, "%s", message.c_str());
}

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    int n = inf.readInt(2, 1000000, "n");

    vector<long long> jury(n);
    for (int i = 0; i < n; i++) jury[i] = ans.readLong(0, MOD - 1, format("jury[%d]", i + 1).c_str());
    if (!ans.seekEof()) quitf(_fail, "jury answer has extra tokens after %d values", n);

    if (ouf.seekEof()) quitf(_wa, "empty output");
    string token = ouf.readToken();
    long long value;
    if (!parseResidue(token, value)) quitf(_wa, "line 1: '%s' is not an integer in [0, 1e9+6]", compress(token).c_str());
    if (value != jury[0]) quitf(_wa, "line 1: expected %lld, found %lld", jury[0], value);

    for (int i = 1; i < n; i++) {
        if (ouf.seekEof()) halfCredit(format("line 1 correct, but only %d of %d values", i, n));
        token = ouf.readToken();
        if (!parseResidue(token, value))
            halfCredit(format("line 1 correct, but line %d: '%s' is not an integer in [0, 1e9+6]", i + 1, compress(token).c_str()));
        if (value != jury[i])
            halfCredit(format("line 1 correct, but line %d: expected %lld, found %lld", i + 1, jury[i], value));
    }
    if (!ouf.seekEof()) halfCredit(format("line 1 correct, but extra tokens after %d values", n));

    quitf(_ok, "n = %d, all values correct", n);
}
