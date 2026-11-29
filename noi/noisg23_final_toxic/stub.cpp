#include "toxic.h"
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <utility>
#include <vector>

// Toxic Gene (Singapore NOI 2023 Finals), stub for the VNOJ communication grader (signature entry).
// Compiled together with the contestant's file (toxic.h interface). It turns the
// function calls into the manager's text protocol over stdin/stdout:
//   manager -> program  "tc"                  once, at the start
//   manager -> program  "n"                   before each call of determine_type
//   program -> manager  "? k v1 c1 ... vk ck" query_sample, the array as k runs:
//                                                value vi repeated ci times, in order
//   manager -> program  "r"                   number of bacteria that survive
//   program -> manager  "! x code"            answer_type(x, c), code = ASCII of c
//   program -> manager  "end"                 determine_type returned
// The manager checks every value. When it stops (verdict given), this stub
// sees end of input or a closed pipe and exits with code 0.

namespace {
int readValue() {
    int v;
    if (std::scanf("%d", &v) != 1) std::exit(0);
    return v;
}

void send() {
    if (std::fflush(stdout) != 0) std::exit(0);
}
}  // namespace

int query_sample(std::vector<int> species) {
    std::vector<std::pair<int, int>> runs;
    for (int v : species) {
        if (!runs.empty() && runs.back().first == v) runs.back().second++;
        else runs.push_back({v, 1});
    }
    std::printf("? %d", (int)runs.size());
    for (auto& r : runs) std::printf(" %d %d", r.first, r.second);
    std::printf("\n");
    send();
    return readValue();
}

void answer_type(int x, char c) {
    std::printf("! %d %d\n", x, (int)c);
    send();
}

int main() {
    std::signal(SIGPIPE, SIG_IGN);
    int tc = readValue();
    for (int t = 0; t < tc; t++) {
        int n = readValue();
        determine_type(n);
        std::printf("end\n");
        send();
    }
    return 0;
}
