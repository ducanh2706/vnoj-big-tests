#include "toxic.h"
#include <cstdio>
#include <cstdlib>
#include <vector>

// Toxic Gene 2 (Singapore NOI 2024 Finals), stub for the VNOJ communication grader (signature entry), compiled with the contestant's code.
// It turns the function calls into the manager's text protocol over stdin/stdout.
//
// Protocol (one line per message, tokens separated by spaces):
//   manager -> grader : n
//   grader -> manager : ? k s_1 ... s_k      query_machine(samples), k = samples.size()
//   manager -> grader : m r_1 ... r_m        the returned vector
//   grader -> manager : ! k c                answer_type(v), k = v.size(), c = v as one string
//                                               (omitted when k = 0; a char other than R/T is sent as '?')
// The manager checks every rule. When it stops answering (verdict given), the grader exits.

std::vector<int> query_machine(std::vector<int> samples) {
    printf("? %d", (int)samples.size());
    for (int s : samples) printf(" %d", s);
    printf("\n");
    fflush(stdout);
    int m;
    if (scanf("%d", &m) != 1) exit(0);
    std::vector<int> res(m);
    for (int& r : res)
        if (scanf("%d", &r) != 1) exit(0);
    return res;
}

void answer_type(std::vector<char> v) {
    printf("! %d", (int)v.size());
    if (!v.empty()) {
        printf(" ");
        for (char c : v) putchar(c == 'R' || c == 'T' ? c : '?');
    }
    printf("\n");
    fflush(stdout);
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    determine_type(n);
    fflush(stdout);
    return 0;
}
