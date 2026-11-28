/*
 * Archaeologist (NOI 2021 Finals): stub for the VNOJ communication grader.
 * Port of official/stub.cpp. Compiled together with archaeologist.h and the
 * contestant's archaeologist.cpp (communication.signature, entry: stub.cpp).
 *
 * The grader puts this process's stdin (fd 0) on the FIFO from the manager
 * and its stdout (fd 1) on the FIFO to the manager.
 *
 * Protocol. All integers are native 32-bit int (little-endian), no text.
 *   manager -> stub, start of a run:
 *     N, K, L, map[0..N-1], lightlevel, cnt, paths[0..cnt-1]
 *   stub -> manager:
 *     byte 1, int level      set_light(level)
 *     byte 2, int corridor   take_path(corridor)
 *     byte 0                 archaeologist() returned
 *   manager -> stub, reply to take_path:
 *     room, cnt, paths[0..cnt-1]
 * The stub serves runs until it reads EOF at the start of a run, then exits 0.
 * If the manager goes away in the middle, the stub exits 0 and the manager's
 * verdict stands.
 */
#include "archaeologist.h"

#include <bits/stdc++.h>
#include <signal.h>
#include <unistd.h>
using namespace std;

static constexpr char COMMAND_END = 0;
static constexpr char COMMAND_SETLIGHT = 1;
static constexpr char COMMAND_TAKEPATH = 2;

static constexpr int input_fd = 0;
static constexpr int output_fd = 1;

static bool read_exact(void* ptr, size_t count) {
    char* p = static_cast<char*>(ptr);
    while (count > 0) {
        ssize_t r = read(input_fd, p, count);
        if (r < 0 && errno == EINTR) continue;
        if (r <= 0) return false;
        p += r;
        count -= static_cast<size_t>(r);
    }
    return true;
}

static bool read_vector(vector<int>& vec) {
    int sz;
    if (!read_exact(&sz, sizeof(int)) || sz < 0) return false;
    vec.assign(sz, 0);
    return sz == 0 || read_exact(vec.data(), sizeof(int) * static_cast<size_t>(sz));
}

static void send_command(char type, int arg, bool with_arg) {
    char buf[1 + sizeof(int)];
    buf[0] = type;
    size_t len = 1;
    if (with_arg) {
        memcpy(buf + 1, &arg, sizeof(int));
        len += sizeof(int);
    }
    const char* p = buf;
    while (len > 0) {
        ssize_t w = write(output_fd, p, len);
        if (w < 0 && errno == EINTR) continue;
        if (w <= 0) _exit(0);
        p += w;
        len -= static_cast<size_t>(w);
    }
}

pair<int, vector<int>> take_path(int corridor) {
    send_command(COMMAND_TAKEPATH, corridor, true);
    int room;
    vector<int> paths;
    if (!read_exact(&room, sizeof(int)) || !read_vector(paths)) _exit(0);
    return make_pair(room, move(paths));
}

void set_light(int level) { send_command(COMMAND_SETLIGHT, level, true); }

int main() {
    signal(SIGPIPE, SIG_IGN);
    int header[3];
    while (read_exact(header, sizeof(header))) {
        const int N = header[0], K = header[1], L = header[2];
        if (N < 1) _exit(0);
        vector<int> parent(N);
        int lightlevel;
        vector<int> paths;
        if (!read_exact(parent.data(), sizeof(int) * static_cast<size_t>(N))) _exit(0);
        if (!read_exact(&lightlevel, sizeof(int))) _exit(0);
        if (!read_vector(paths)) _exit(0);
        archaeologist(N, K, L, move(parent), lightlevel, move(paths));
        send_command(COMMAND_END, 0, false);
    }
    return 0;
}
