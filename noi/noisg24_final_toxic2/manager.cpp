/*
 * Manager for "Toxic Gene 2" (Singapore NOI 2024 Finals), VNOJ communication grader.
 * Same checks and score as interactor.cpp; only the channel changes.
 *
 * WHY COMMUNICATION: the task is function-style (toxic.h). VNOI judge-server picks
 * the signature grader before the interactive one, so "header + interactor" cannot
 * be combined. The communication grader runs 1 user process built from stub.cpp +
 * the contestant's file + toxic.h, and this manager talks to it through fifos.
 *
 * HOW VNOJ RUNS IT (dmoj/graders/communication.py, contrib type "testlib")
 *   manager argv: u0_to_m m_to_u0      stdin: the test file (.in)
 *   user process 0: stub.cpp + contestant + toxic.h, no arguments,
 *   stdin = m_to_u0, stdout = u0_to_m. The judge opens m_to_u0 then u0_to_m,
 *   so this manager opens m_to_u0 (write) first, then u0_to_m (read).
 *   Verdict = exit code: 0 AC, 1 WA, 3 judge failure, 7 partial with "points X"
 *   on stderr. X is ABSOLUTE points: batch 1 is worth 10 (all or nothing),
 *   batch 2 is worth 90 (90 * sqrt(21 / q) when q > 21 queries).
 *
 * PROTOCOL (text, one line per message, same as interactor.cpp / stub.cpp)
 *   manager -> stub : n
 *   stub -> manager : ? k s_1 ... s_k      one query_machine call, 0 <= k <= 1000, 0 <= s_i < n
 *   manager -> stub : m r_1 ... r_m        the vector query_machine returns
 *   stub -> manager : ! k c                answer_type; k = size of v, c = v as one string
 * After "!" the manager closes its fifo; any output after "!" is WA.
 */
#include "testlib.h"
#include <csignal>
#include <cstdio>
#include <fcntl.h>
#include <string>
#include <unistd.h>
#include <cmath>
#include <vector>

FILE* toUser;
FILE* fromUser;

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
    if (argc != 3) quitf(_fail, "usage: manager u0_to_m m_to_u0 < input");
    inf.init(stdin, _input);
    toUser = openFifo(argv[2], O_WRONLY, "w");
    fromUser = openFifo(argv[1], O_RDONLY, "r");
}

// testlib reads a non-std file with a buffered fread, which blocks on a fifo.
// Marking the stream as a std handle makes it read one char at a time, as an
// interactor reads stdin. Called after the first message is sent.
void attachUserOutput() {
    ouf.mode = _output;
    ouf.name = "contestant";
    ouf.stdfile = true;
    ouf.reset(fromUser);
}

const int MAX_Q = 1000;
const int MAX_K = 1000;

long long readNumber(const char* what) {
    if (ouf.seekEof()) quitf(_wa, "unexpected end of output, expected %s", what);
    std::string t = ouf.readToken();
    bool ok = !t.empty() && t.size() <= 9;
    for (char c : t) ok = ok && c >= '0' && c <= '9';
    if (!ok) quitf(_wa, "expected %s, found '%s'", what, compress(t).c_str());
    return std::stoll(t);
}

int main(int argc, char* argv[]) {
    registerManager(argc, argv);

    int subtask = inf.readInt(0, 2, "subtask");
    int n = inf.readInt(2, 1000, "n");
    std::string type = inf.readToken();
    if ((int)type.size() != n) quitf(_fail, "type string has length %d, expected %d", (int)type.size(), n);
    int toxicCount = 0;
    for (char c : type) {
        if (c != 'R' && c != 'T') quitf(_fail, "bad type char '%c'", c);
        toxicCount += c == 'T';
    }
    if (toxicCount == 0 || toxicCount == n) quitf(_fail, "need at least one R and one T");
    if (subtask == 1 && type[0] != 'T') quitf(_fail, "subtask 1 needs species 0 toxic");

    fprintf(toUser, "%d\n", n);
    fflush(toUser);
    attachUserOutput();

    int q = 0;
    std::vector<int> samples, deathAt, dyingAt;
    while (true) {
        if (ouf.seekEof()) quitf(_wa, "unexpected end of output after %d queries, answer_type not called", q);
        std::string op = ouf.readToken();
        if (op == "?") {
            if (++q > MAX_Q) quitf(_wa, "more than %d queries", MAX_Q);
            long long k = readNumber("number of samples");
            if (k > MAX_K) quitf(_wa, "query %d has %lld samples, more than %d", q, k, MAX_K);
            samples.assign(k, 0);
            for (int i = 0; i < k; i++) {
                long long s = readNumber("species");
                if (s >= n) quitf(_wa, "query %d: species %lld is not in [0, %d)", q, s, n);
                samples[i] = (int)s;
            }
            // A Regular sample dies at the iteration equal to its distance to the nearest Toxic sample.
            const int NEVER = MAX_K + 1;
            deathAt.assign(k, NEVER);
            for (int i = 0, last = -1; i < k; i++) {
                if (type[samples[i]] == 'T') last = i;
                else if (last >= 0) deathAt[i] = i - last;
            }
            for (int i = (int)k - 1, next = -1; i >= 0; i--) {
                if (type[samples[i]] == 'T') next = i, deathAt[i] = NEVER;
                else if (next >= 0) deathAt[i] = std::min(deathAt[i], next - i);
            }
            int lastIter = 0;
            dyingAt.assign(k + 2, 0);
            for (int i = 0; i < k; i++)
                if (deathAt[i] != NEVER) dyingAt[deathAt[i]]++, lastIter = std::max(lastIter, deathAt[i]);
            std::string reply;
            if (lastIter == 0) {
                reply = "1 " + std::to_string(k);
            } else {
                reply = std::to_string(lastIter);
                int alive = (int)k;
                for (int it = 1; it <= lastIter; it++) {
                    alive -= dyingAt[it];
                    reply += " " + std::to_string(alive);
                }
            }
            fprintf(toUser, "%s\n", reply.c_str());
            fflush(toUser);
        } else if (op == "!") {
            long long k = readNumber("answer size");
            if (k != n) quitf(_wa, "answer_type got %lld elements, expected %d", k, n);
            if (ouf.seekEof()) quitf(_wa, "unexpected end of output, expected the answer string");
            std::string v = ouf.readToken();
            if ((int)v.size() != n) quitf(_wa, "answer string has length %d, expected %d", (int)v.size(), n);
            for (int i = 0; i < n; i++)
                if (v[i] != type[i]) quitf(_wa, "species %d is '%c', answered '%c'", i, type[i], v[i]);
            break;
        } else {
            quitf(_wa, "expected '?' or '!', found '%s'", compress(op).c_str());
        }
    }

    fflush(toUser);
    fclose(toUser);
    if (!ouf.seekEof()) quitf(_wa, "extra output after answer_type");

    if (subtask != 2 || q <= 21) quitf(_ok, "subtask %d, %d queries", subtask, q);
    quitp(90.0 * std::sqrt(21.0 / q), "subtask 2, %d queries, %.4f of the points", q, std::sqrt(21.0 / q));
}
