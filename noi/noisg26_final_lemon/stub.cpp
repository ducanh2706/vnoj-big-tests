/*
 * Stub for "Lemon" (Singapore NOI 2026 Finals), VNOJ communication grader.
 * Port of the official CMS stub (official/stub.cpp). VNOJ compiles it with
 * the contestant's lemon.cpp and lemon.h (signature grader). Two copies run,
 * with no arguments; stdin and stdout are fifos to the manager.
 * The first message from the manager gives the role, not argv[1].
 *
 * PROTOCOL (binary, native int32; byte strings are raw bytes)
 *   M2U = 0x4C454D31 starts every manager message, U2M = 0x4C454D32 starts
 *   every stub message.
 *   Start:   M -> S: M2U role        (0 = Takina, 1 = Chisato)
 *   Takina, for each game:
 *            M -> S: M2U subtask n p[1..n]
 *            S -> M: U2M x b[0..x-1]              (b = init(subtask, n, p))
 *            M -> S: M2U l                        (lemon label)
 *            S -> M: U2M k u[1..k]                (labels with receive_fruit = false)
 *   Chisato, for each game:
 *            M -> S: M2U subtask n x b[0..x-1] k u[1..k]
 *            S -> M: U2M answer(subtask, n, b, uneaten)
 *   End:     M -> S: M2U -1, the stub exits normally.
 *   If the manager closes the fifos (it has a verdict), the stub exits with code 0.
 */
#include "lemon.h"

#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <unistd.h>
#include <vector>

namespace {

const int M2U = 0x4C454D31;
const int U2M = 0x4C454D32;

FILE* fin = stdin;
FILE* fout = stdout;

[[noreturn]] void quietExit() {
    _exit(0);
}

int readInt() {
    int v;
    if (fread(&v, sizeof v, 1, fin) != 1) quietExit();
    return v;
}

void readInts(int* a, int len) {
    if (len > 0 && fread(a, sizeof(int), len, fin) != (size_t)len) quietExit();
}

void readHeader() {
    if (readInt() != M2U) quietExit();
}

void writeInt(int v) {
    if (fwrite(&v, sizeof v, 1, fout) != 1) quietExit();
}

void writeInts(const int* a, int len) {
    if (len > 0 && fwrite(a, sizeof(int), len, fout) != (size_t)len) quietExit();
}

void flushOut() {
    if (fflush(fout) != 0) quietExit();
}

[[noreturn]] void runTakina() {
    for (;;) {
        readHeader();
        int subtask = readInt();
        if (subtask == -1) {
            fflush(fout);
            exit(0);
        }
        int n = readInt();
        if (n < 1) quietExit();
        std::vector<int> p(n + 1, 0);
        readInts(p.data() + 1, n);

        std::string b = init(subtask, n, p);
        writeInt(U2M);
        writeInt((int)b.size());
        if (!b.empty() && fwrite(b.data(), 1, b.size(), fout) != b.size()) quietExit();
        flushOut();

        readHeader();
        int lemon = readInt();
        std::vector<int> uneaten;
        for (int i = 1; i <= n; i++)
            if (!receive_fruit(p[i], p[i] == lemon)) uneaten.push_back(p[i]);

        writeInt(U2M);
        writeInt((int)uneaten.size());
        writeInts(uneaten.data(), (int)uneaten.size());
        flushOut();
    }
}

[[noreturn]] void runChisato() {
    for (;;) {
        readHeader();
        int subtask = readInt();
        if (subtask == -1) {
            fflush(fout);
            exit(0);
        }
        int n = readInt();
        int x = readInt();
        if (x < 0) quietExit();
        std::string b(x, '0');
        if (x > 0 && fread(&b[0], 1, x, fin) != (size_t)x) quietExit();
        int k = readInt();
        if (k < 0) quietExit();
        std::vector<int> uneaten(k + 1, 0);
        readInts(uneaten.data() + 1, k);

        int ans = answer(subtask, n, b, uneaten);
        writeInt(U2M);
        writeInt(ans);
        flushOut();
    }
}

}  // namespace

int main() {
    signal(SIGPIPE, SIG_IGN);
    readHeader();
    int role = readInt();
    if (role == 0) runTakina();
    if (role == 1) runChisato();
    quietExit();
}
