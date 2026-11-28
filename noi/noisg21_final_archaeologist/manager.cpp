/*
 * Archaeologist (NOI 2021 Finals): manager for the VNOJ communication grader.
 * Port of official/manager.cpp (CMS Communication task).
 *
 * init.yml (see also communication.yml):
 *   communication:
 *     type: testlib
 *     num_processes: 4
 *     manager:
 *       files: manager.cpp
 *       lang: CPP17
 *     signature:
 *       entry: stub.cpp
 *       header: archaeologist.h   # copy official/archaeologist.h to the package root
 *
 * How the grader runs this (dmoj/graders/communication.py):
 *   argv = u0_to_m m_to_u0 u1_to_m m_to_u1 ...   (one pair per user process)
 *   stdin = the test's .in file, stdout = feedback, stderr = extended feedback.
 *   Exit code 0 = AC, 1 = WA (contrib module "testlib").
 *   Each user process has its stdin on m_to_uI and its stdout on uI_to_m.
 *
 * Test input (.in):
 *   seed
 *   N K L
 *   map[1] ... map[N-1]
 *
 * Protocol. All integers are native 32-bit int (little-endian), no text.
 *   The manager runs K archaeologists one after another. Each run goes to a
 *   user process chosen at random (seeded by "seed"), as in the CMS manager.
 *   A process can get zero, one or many runs, so globals do not carry over.
 *
 *   manager -> user, start of a run:
 *     N, K, L, map[0..N-1] (map[0] = -1), lightlevel of room 0,
 *     cnt, paths[0..cnt-1]
 *   user -> manager, any number of commands:
 *     byte 1, int level      set_light(level), needs 0 <= level <= L
 *     byte 2, int corridor   take_path(corridor), needs 0 <= corridor < cnt
 *     byte 0                 end of this run (archaeologist() returned)
 *   manager -> user, reply to take_path:
 *     room, cnt, paths[0..cnt-1]
 *   After the K-th run the manager closes every m_to_uI. A stub that reads
 *   EOF at the start of a run exits with code 0. The manager then reads every
 *   uI_to_m up to EOF. Any byte there is extra output.
 *
 * Verdict: AC if every room was entered by some archaeologist. WA on a bad
 * command byte, an argument out of range, a truncated message, a user process
 * that closes its pipe early (crash, exit()), extra output, or rooms left.
 */
#include <bits/stdc++.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
using namespace std;

static constexpr char COMMAND_END = 0;
static constexpr char COMMAND_SETLIGHT = 1;
static constexpr char COMMAND_TAKEPATH = 2;

struct Pipes {
    int to_user = -1;
    int from_user = -1;
};

static vector<Pipes> children;

[[noreturn]] static void verdict(int code, const string& msg) {
    cout << msg << endl;
    cerr << msg << endl;
    exit(code);
}

[[noreturn]] static void wrong(const string& msg) { verdict(1, "Wrong Answer: " + msg); }

static bool read_exact(int fd, void* ptr, size_t count) {
    char* p = static_cast<char*>(ptr);
    while (count > 0) {
        ssize_t r = read(fd, p, count);
        if (r < 0 && errno == EINTR) continue;
        if (r <= 0) return false;
        p += r;
        count -= static_cast<size_t>(r);
    }
    return true;
}

static bool write_all(int fd, const vector<int>& buf) {
    const char* p = reinterpret_cast<const char*>(buf.data());
    size_t count = buf.size() * sizeof(int);
    while (count > 0) {
        ssize_t w = write(fd, p, count);
        if (w < 0 && errno == EINTR) continue;
        if (w <= 0) return false;
        p += w;
        count -= static_cast<size_t>(w);
    }
    return true;
}

static vector<int> prep_paths(vector<vector<int>>& adjlist, const vector<int>& levels, int room, mt19937_64& rng) {
    shuffle(adjlist[room].begin(), adjlist[room].end(), rng);
    vector<int> ret;
    ret.reserve(adjlist[room].size());
    for (int x : adjlist[room]) ret.push_back(levels[x]);
    return ret;
}

static void append_vector(vector<int>& buf, const vector<int>& vec) {
    buf.push_back(static_cast<int>(vec.size()));
    buf.insert(buf.end(), vec.begin(), vec.end());
}

int main(int argc, char** argv) {
    ios_base::sync_with_stdio(false);
    signal(SIGPIPE, SIG_IGN);

    if (argc < 3 || (argc - 1) % 2 != 0) verdict(3, "manager: expected pairs of FIFO paths");
    const int num_children = (argc - 1) / 2;

    uint64_t seed;
    int N, K, L;
    if (!(cin >> seed >> N >> K >> L) || N < 1 || K < 1 || L < 0) verdict(3, "manager: bad test input");
    mt19937_64 rng(seed);

    vector<vector<int>> adjlist(N);
    vector<int> levels(N, 0);
    vector<bool> explored(N, false);
    vector<int> parent(N, -1);
    for (int i = 1; i < N; ++i) {
        if (!(cin >> parent[i]) || parent[i] < 0 || parent[i] >= i) verdict(3, "manager: bad map in test input");
        adjlist[parent[i]].push_back(i);
    }

    for (int i = 0; i < num_children; ++i) {
        Pipes p;
        p.to_user = open(argv[i * 2 + 2], O_WRONLY);
        p.from_user = open(argv[i * 2 + 1], O_RDONLY);
        if (p.to_user < 0 || p.from_user < 0) verdict(3, "manager: cannot open FIFO");
        children.push_back(p);
    }

    for (int run = 0; run < K; ++run) {
        const int child = uniform_int_distribution<int>(0, num_children - 1)(rng);
        const Pipes& p = children[child];
        vector<int> paths = prep_paths(adjlist, levels, 0, rng);
        explored[0] = true;
        int room = 0;

        vector<int> buf;
        buf.reserve(N + 5 + paths.size());
        buf.push_back(N);
        buf.push_back(K);
        buf.push_back(L);
        buf.insert(buf.end(), parent.begin(), parent.end());
        buf.push_back(levels[0]);
        append_vector(buf, paths);
        if (!write_all(p.to_user, buf)) wrong("user process ended before archaeologist " + to_string(run + 1));

        while (true) {
            char type;
            if (!read_exact(p.from_user, &type, 1))
                wrong("archaeologist " + to_string(run + 1) + " did not return (crash or exit)");
            if (type == COMMAND_END) break;
            int arg;
            if (type != COMMAND_SETLIGHT && type != COMMAND_TAKEPATH) wrong("unexpected output from user process");
            if (!read_exact(p.from_user, &arg, sizeof(int))) wrong("truncated message from user process");
            if (type == COMMAND_SETLIGHT) {
                if (arg < 0 || arg > L) wrong("Invalid argument passed to set_light()");
                levels[room] = arg;
            } else {
                if (arg < 0 || arg >= static_cast<int>(adjlist[room].size()))
                    wrong("Invalid argument passed to take_path()");
                room = adjlist[room][arg];
                vector<int> next = prep_paths(adjlist, levels, room, rng);
                explored[room] = true;
                vector<int> reply;
                reply.reserve(next.size() + 2);
                reply.push_back(room);
                append_vector(reply, next);
                if (!write_all(p.to_user, reply)) wrong("user process ended during take_path()");
            }
        }
    }

    for (const Pipes& p : children) close(p.to_user);
    for (const Pipes& p : children) {
        char c;
        if (read_exact(p.from_user, &c, 1)) wrong("extra output from user process");
        close(p.from_user);
    }

    int missing = static_cast<int>(count(explored.begin(), explored.end(), false));
    if (missing > 0) wrong(to_string(missing) + " room(s) not explored");
    verdict(0, "All rooms explored successfully");
}
