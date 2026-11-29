/*
 * Manager for "Toxic Gene" (Singapore NOI 2023 Finals), VNOJ communication grader.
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
 *   on stderr. X is ABSOLUTE points: all tests are one batch worth 100.
 *
 * PROTOCOL (text, one message per line, same as interactor.cpp / stub.cpp)
 *   manager -> stub  "tc"                  once, at the start
 *   manager -> stub  "n"                   before each call of determine_type
 *   stub -> manager  "? k v1 c1 ... vk ck" query_sample, the array as k runs:
 *                                          value vi repeated ci times, in order
 *   manager -> stub  "r"                   number of bacteria that survive
 *   stub -> manager  "! x code"            answer_type(x, c), code = ASCII of c
 *   stub -> manager  "end"                 determine_type returned
 * After the last "end" the stub must exit without more output.
 */
#include "testlib.h"
#include <csignal>
#include <cstdio>
#include <fcntl.h>
#include <string>
#include <unistd.h>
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

const int MAX_N = 300;
const int MAX_SAMPLE = 300;
const int MAX_Q = 600;

long long readNumber(const char* name, long long lo, long long hi) {
    if (ouf.seekEof()) quitf(_wa, "unexpected end of output while reading %s", name);
    std::string s = ouf.readToken();
    size_t start = (!s.empty() && s[0] == '-') ? 1 : 0;
    if (s.size() == start || s.size() > 11) quitf(_wa, "%s: expected an integer, found '%s'", name, s.c_str());
    long long x = 0;
    for (size_t i = start; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') quitf(_wa, "%s: expected an integer, found '%s'", name, s.c_str());
        x = x * 10 + (s[i] - '0');
    }
    if (start) x = -x;
    if (x < lo || x > hi) quitf(_wa, "%s = %lld is out of range [%lld, %lld]", name, x, lo, hi);
    return x;
}

double scoreOf(int m) {
    if (m > 600) return 0;
    if (m > 340) return 2 + 7.0 * (600 - m) / 260;
    if (m > 275) return 9 + 15.0 * (340 - m) / 65;
    if (m > 190) return 24 + 22.0 * (275 - m) / 85;
    if (m > 150) return 46 + 54.0 * (190 - m) / 40;
    return 100;
}

int main(int argc, char* argv[]) {
    registerManager(argc, argv);

    std::string first = inf.readToken();
    bool numeric = !first.empty();
    for (char ch : first)
        if (ch < '0' || ch > '9') numeric = false;
    int tc = numeric ? atoi(first.c_str()) : inf.readInt(1, 100, "tc");
    if (tc < 1 || tc > 100) quitf(_fail, "tc = %d is out of range", tc);
    int n = inf.readInt(1, MAX_N, "n");
    std::vector<std::string> types(tc);
    for (int t = 0; t < tc; t++) {
        types[t] = inf.readToken();
        if ((int)types[t].size() != n) quitf(_fail, "call %d: string length is not n", t + 1);
        if (types[t].find_first_not_of("RST") != std::string::npos) quitf(_fail, "call %d: bad letter", t + 1);
        if (types[t].find('T') == std::string::npos) quitf(_fail, "call %d: no toxic species", t + 1);
    }

    std::fprintf(toUser, "%d\n", tc);
    std::fflush(toUser);
    attachUserOutput();

    std::vector<int> counts;
    int m = 0;
    for (int t = 0; t < tc; t++) {
        const std::string& type = types[t];
        std::vector<bool> answered(n + 1, false);
        int queries = 0;
        std::fprintf(toUser, "%d\n", n);
        std::fflush(toUser);
        while (true) {
            if (ouf.seekEof()) quitf(_wa, "call %d: unexpected end of output after %d queries", t + 1, queries);
            std::string tok = ouf.readToken();
            if (tok == "?") {
                if (++queries > MAX_Q) quitf(_wa, "call %d: more than %d queries", t + 1, MAX_Q);
                int k = (int)readNumber("number of runs", 0, MAX_SAMPLE);
                int total = 0, regular = 0, strong = 0;
                bool toxic = false;
                for (int i = 0; i < k; i++) {
                    int v = (int)readNumber("species", 1, n);
                    int c = (int)readNumber("run length", 1, MAX_SAMPLE);
                    total += c;
                    if (total > MAX_SAMPLE) quitf(_wa, "call %d, query %d: sample has more than %d bacteria", t + 1, queries, MAX_SAMPLE);
                    char ty = type[v - 1];
                    if (ty == 'T') toxic = true;
                    else if (ty == 'R') regular += c;
                    else strong += c;
                }
                std::fprintf(toUser, "%d\n", toxic ? strong : regular + strong);
                std::fflush(toUser);
            } else if (tok == "!") {
                int x = (int)readNumber("x", 1, n);
                int code = (int)readNumber("c", -128, 255);
                if (code != 'R' && code != 'S' && code != 'T') quitf(_wa, "call %d: answer_type(%d, c) with c code %d, not R/S/T", t + 1, x, code);
                if (code != type[x - 1]) quitf(_wa, "call %d: species %d is %c, answered %c", t + 1, x, type[x - 1], (char)code);
                answered[x] = true;
            } else if (tok == "end") {
                for (int x = 1; x <= n; x++)
                    if (!answered[x]) quitf(_wa, "call %d: species %d was not answered", t + 1, x);
                break;
            } else {
                quitf(_wa, "call %d: expected '?', '!' or 'end', found '%s'", t + 1, tok.c_str());
            }
        }
        counts.push_back(queries);
        if (queries > m) m = queries;
    }

    std::fclose(toUser);
    if (!ouf.seekEof()) quitf(_wa, "extra output after the last call");

    double score = scoreOf(m);
    if (score >= 100) quitf(_ok, "m = %d", m);
    quitp(score, "m = %d, score %.4f / 100", m, score);
}
