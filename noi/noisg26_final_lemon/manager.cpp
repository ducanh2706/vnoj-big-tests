/*
 * Manager for "Lemon" (Singapore NOI 2026 Finals), VNOJ communication grader.
 * Port of the official CMS manager (official/manager.cpp).
 *
 * HOW VNOJ RUNS IT (dmoj/graders/communication.py, contrib type "testlib")
 *   manager  argv: u0_to_m m_to_u0 u1_to_m m_to_u1   stdin: the test file (.in)
 *   user process i (i = 0, 1): the same binary (stub.cpp + lemon.cpp + lemon.h),
 *   started with no arguments, stdin = m_to_ui, stdout = ui_to_m.
 *   The judge opens m_to_ui (read) and then ui_to_m (write) for i = 0, then i = 1,
 *   so this manager opens them in the same order (write end, then read end).
 *   Verdict = exit code: 0 AC, 1 WA, 3 judge failure, 7 partial with
 *   "points X" on stderr. X is ABSOLUTE points, 0 <= X <= case points.
 *   A case inside a batch inherits the batch points, so X = fraction * weight
 *   of the subtask (10 / 30 / 60). The subtask is the first number of the test.
 *   The batch points in init.yml MUST be 10, 30, 60 (see communication.yml).
 *
 * PROTOCOL (binary, native int32; byte strings are raw bytes)
 *   M2U = 0x4C454D31 starts every manager message, U2M = 0x4C454D32 starts
 *   every user message.
 *   Start:   M -> proc 0: M2U 0      (role: Takina, calls init + receive_fruit)
 *            M -> proc 1: M2U 1      (role: Chisato, calls answer)
 *   Phase 1, for each game in file order, with proc 0:
 *            M -> U: M2U subtask n p[1..n]
 *            U -> M: U2M x b[0..x-1]              (b = string returned by init)
 *            M -> U: M2U l                        (lemon label, sent only after b)
 *            U -> M: U2M k u[1..k]                (uneaten labels, any order)
 *   End:     M -> U: M2U -1, then proc 0 must exit with no more output.
 *   Phase 2, for each game in a shuffled order, with proc 1:
 *            M -> U: M2U subtask n x b[0..x-1] k u[1..k]   (u sorted)
 *            U -> M: U2M answer
 *   End:     M -> U: M2U -1, then proc 1 must exit with no more output.
 *
 * SCORE (statement): xMax = max |b|, yMax = max eaten over all games of the test.
 *   Subtask 1: yMax > 2 -> 0, else min(288 / xMax, 1).
 *   Subtask 2: yMax > 9 -> 0, else min(30 / xMax, 1).
 *   Subtask 3: min(20 / (xMax + yMax), 1).
 *   Fraction 0 and every protocol fault give WA.
 */
#include "testlib.h"

#include <algorithm>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <fcntl.h>
#include <random>
#include <string>
#include <unistd.h>
#include <vector>

using namespace std;

const int M2U = 0x4C454D31;
const int U2M = 0x4C454D32;
const int MAX_X = 5000;
const double SUBTASK_POINTS[4] = {0, 10, 30, 60};

FILE* toUser[2];
FILE* fromUser[2];
const char* ROLE_NAME[2] = {"Takina (process 0)", "Chisato (process 1)"};

FILE* openFifo(const char* path, int flags, const char* mode) {
    int fd = open(path, flags);
    if (fd < 0) quitf(_fail, "cannot open fifo '%s'", path);
    FILE* f = fdopen(fd, mode);
    if (!f) quitf(_fail, "cannot fdopen fifo '%s'", path);
    return f;
}

void registerManager(int argc, char* argv[]) {
    __testlib_ensuresPreconditions();
    TestlibFinalizeGuard::registered = true;
    testlibMode = _interactor;
    __testlib_set_binary(stdin);
    ouf.mode = _output;
    signal(SIGPIPE, SIG_IGN);
    if (argc != 5) quitf(_fail, "usage: manager u0_to_m m_to_u0 u1_to_m m_to_u1 < input");
    inf.init(stdin, _input);
    for (int i = 0; i < 2; i++) {
        toUser[i] = openFifo(argv[2 + 2 * i], O_WRONLY, "w");
        fromUser[i] = openFifo(argv[1 + 2 * i], O_RDONLY, "r");
    }
}

void sendInt(int who, int v) {
    fwrite(&v, sizeof v, 1, toUser[who]);
}

void sendInts(int who, const int* a, int len) {
    if (len > 0) fwrite(a, sizeof(int), len, toUser[who]);
}

void sendBytes(int who, const string& s) {
    if (!s.empty()) fwrite(s.data(), 1, s.size(), toUser[who]);
}

void flushUser(int who) {
    fflush(toUser[who]);
}

int recvInt(int who) {
    int v;
    if (fread(&v, sizeof v, 1, fromUser[who]) != 1)
        quitf(_wa, "%s stopped sending data (crashed, exited or wrote too little)", ROLE_NAME[who]);
    return v;
}

void recvInts(int who, int* a, int len) {
    if (len > 0 && fread(a, sizeof(int), len, fromUser[who]) != (size_t)len)
        quitf(_wa, "%s stopped sending data (crashed, exited or wrote too little)", ROLE_NAME[who]);
}

void recvBytes(int who, string& s, int len) {
    s.assign(len, '\0');
    if (len > 0 && fread(&s[0], 1, len, fromUser[who]) != (size_t)len)
        quitf(_wa, "%s stopped sending data (crashed, exited or wrote too little)", ROLE_NAME[who]);
}

void recvHeader(int who) {
    if (recvInt(who) != U2M)
        quitf(_wa, "%s sent a malformed message (did the solution write to stdout?)", ROLE_NAME[who]);
}

void finishUser(int who) {
    sendInt(who, M2U);
    sendInt(who, -1);
    flushUser(who);
    fclose(toUser[who]);
    char c;
    if (fread(&c, 1, 1, fromUser[who]) == 1)
        quitf(_wa, "%s wrote extra output after the last message", ROLE_NAME[who]);
    fclose(fromUser[who]);
}

struct Game {
    int n, lemon;
    string b;
    vector<int> uneaten;
};

int main(int argc, char* argv[]) {
    registerManager(argc, argv);

    for (int who = 0; who < 2; who++) {
        sendInt(who, M2U);
        sendInt(who, who);
        flushUser(who);
    }

    int subtask = inf.readInt(1, 3, "subtask");
    int t = inf.readInt(1, 10000, "t");
    vector<Game> games(t);
    uint64_t seed = 0x9E3779B97F4A7C15ULL ^ (uint64_t)subtask ^ ((uint64_t)t << 32);
    int xMax = 0, yMax = 0;
    vector<int> p, mark;

    for (int g = 0; g < t; g++) {
        int n = inf.readInt(1, 1000000, "n");
        int lemon = inf.readInt(1, n, "l");
        p.assign(n, 0);
        for (int i = 0; i < n; i++) {
            p[i] = inf.readInt(1, n, "p_i");
            seed = seed * 1000003ULL + (uint64_t)p[i];
        }
        seed = seed * 1000003ULL + (uint64_t)lemon;

        sendInt(0, M2U);
        sendInt(0, subtask);
        sendInt(0, n);
        sendInts(0, p.data(), n);
        flushUser(0);

        recvHeader(0);
        int x = recvInt(0);
        if (x < 0 || x > MAX_X)
            quitf(_wa, "game %d: init() returned a string of length %d, outside [0, %d]", g + 1, x, MAX_X);
        string b;
        recvBytes(0, b, x);
        for (int i = 0; i < x; i++)
            if (b[i] != '0' && b[i] != '1')
                quitf(_wa, "game %d: init() returned a string with a character other than '0' and '1' at position %d",
                      g + 1, i);

        sendInt(0, M2U);
        sendInt(0, lemon);
        flushUser(0);

        recvHeader(0);
        int k = recvInt(0);
        if (k == 0) quitf(_wa, "game %d: Takina ate the lemon", g + 1);
        if (k < 0 || k > n) quitf(_wa, "game %d: invalid number of uneaten fruits %d", g + 1, k);
        vector<int> uneaten(k);
        recvInts(0, uneaten.data(), k);
        mark.assign(n + 1, 0);
        for (int v : uneaten) {
            if (v < 1 || v > n || mark[v]) quitf(_wa, "game %d: malformed list of uneaten fruits", g + 1);
            mark[v] = 1;
        }
        if (!mark[lemon]) quitf(_wa, "game %d: Takina ate the lemon", g + 1);
        sort(uneaten.begin(), uneaten.end());

        xMax = max(xMax, x);
        yMax = max(yMax, n - k);
        games[g] = {n, lemon, std::move(b), std::move(uneaten)};
    }
    if (!inf.seekEof()) quitf(_fail, "extra data at the end of the test file");
    finishUser(0);

    vector<int> order(t);
    for (int i = 0; i < t; i++) order[i] = i;
    mt19937_64 rng(seed);
    shuffle(order.begin(), order.end(), rng);

    for (int g : order) {
        const Game& gm = games[g];
        int k = (int)gm.uneaten.size();
        sendInt(1, M2U);
        sendInt(1, subtask);
        sendInt(1, gm.n);
        sendInt(1, (int)gm.b.size());
        sendBytes(1, gm.b);
        sendInt(1, k);
        sendInts(1, gm.uneaten.data(), k);
        flushUser(1);

        recvHeader(1);
        int ans = recvInt(1);
        if (ans != gm.lemon)
            quitf(_wa, "game %d: answer() returned %d, the lemon is %d", g + 1, ans, gm.lemon);
    }
    finishUser(1);

    double frac;
    if (subtask == 1)
        frac = yMax > 2 ? 0.0 : (xMax == 0 ? 1.0 : min(288.0 / xMax, 1.0));
    else if (subtask == 2)
        frac = yMax > 9 ? 0.0 : (xMax == 0 ? 1.0 : min(30.0 / xMax, 1.0));
    else
        frac = xMax + yMax == 0 ? 1.0 : min(20.0 / (xMax + yMax), 1.0);

    if (frac >= 1.0) quitf(_ok, "subtask %d: x = %d, y = %d", subtask, xMax, yMax);
    if (frac <= 0.0) quitf(_wa, "subtask %d: x = %d, y = %d, too many fruits eaten", subtask, xMax, yMax);
    quitp(frac * SUBTASK_POINTS[subtask], "subtask %d: x = %d, y = %d, ratio %.6f", subtask, xMax, yMax, frac);
}
