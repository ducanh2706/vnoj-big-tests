// Lemon (Singapore NOI 2026): the 3 official per-subtask solutions in one file.
// sub1 = sol_3.cpp, sub2 = sol_16_opt.cpp, sub3 = sol_17_opt.cpp, each in its own namespace.
// init() and answer() get the subtask; receive_fruit() uses the one remembered by init().
#include "lemon.h"
#include <algorithm>
#include <set>
#include <string>
#include <vector>

// ===== subtask 1: official sol_3.cpp =====
namespace sub1 {

static std::vector<int> g_perm;
static int g_n;
static int g_lemon_pos;
static std::vector<int> g_last32;
static std::vector<int> g_last32_sorted;
static std::set<int> g_last32_set;
static bool g_lemon_in_last32;
static int g_encode_val;
static bool g_seen_lemon;
static bool g_ate;
static int g_pos_counter;
static int g_eat_i, g_eat_j;
static int g_eaten_count;

std::string init(int subtask, int n, std::vector<int> p) {
    g_perm = p; g_n = n; g_seen_lemon = false; g_ate = false;
    g_pos_counter = 0; g_lemon_pos = -1; g_eaten_count = 0;

    g_last32.clear(); g_last32_sorted.clear(); g_last32_set.clear();
    int start = n - 31;
    for (int i = start; i <= n; i++) {
        g_last32.push_back(p[i]);
        g_last32_set.insert(p[i]);
    }
    g_last32_sorted = g_last32;
    std::sort(g_last32_sorted.begin(), g_last32_sorted.end());

    std::string B; B.reserve(32 * 9);
    for (int i = 0; i < 32; i++) {
        int val = g_last32[i];
        for (int bit = 8; bit >= 0; bit--) B.push_back(((val >> bit) & 1) ? '1' : '0');
    }

    g_eat_i = -1; g_eat_j = -1;
    g_lemon_in_last32 = false; g_encode_val = -1;
    return B;
}

bool receive_fruit(int id, bool is_lemon) {
    int pos = g_pos_counter++;
    int start = g_n - 32;

    if (is_lemon) {
        g_lemon_pos = pos;
        g_seen_lemon = true;
        if (pos >= start) {
            g_lemon_in_last32 = true;
        } else {
            std::vector<int> non_last32;
            non_last32.reserve(g_n - 32);
            for (int i = 1; i <= g_n; i++) {
                if (g_last32_set.find(i) == g_last32_set.end()) non_last32.push_back(i);
            }
            int rank = (int)(std::lower_bound(non_last32.begin(), non_last32.end(), id) - non_last32.begin());
            g_encode_val = rank;
            int v = rank;
            g_eat_j = 1;
            while ((g_eat_j + 1) * g_eat_j / 2 <= v) g_eat_j++;
            g_eat_i = v - g_eat_j * (g_eat_j - 1) / 2;
        }
        return false;
    }

    if (g_lemon_in_last32) {
        if (g_seen_lemon && !g_ate && pos > g_lemon_pos) {
            g_ate = true; return true;
        }
        return false;
    }

    if (pos >= start && g_seen_lemon && !g_lemon_in_last32) {
        int idx = (int)(std::lower_bound(g_last32_sorted.begin(), g_last32_sorted.end(), id) - g_last32_sorted.begin());
        if (idx == g_eat_i || idx == g_eat_j) {
            if (g_eaten_count < 2) {
                g_eaten_count++; return true;
            }
        }
    }
    return false;
}

int answer(int subtask, int n, std::string b, std::vector<int> uneaten) {
    std::vector<int> last32_perm(32);
    for (int i = 0; i < 32; i++) {
        int val = 0;
        for (int bit = 8; bit >= 0; bit--) val |= (b[i * 9 + (8 - bit)] - '0') << bit;
        last32_perm[i] = val;
    }

    std::vector<int> last32_sorted = last32_perm;
    std::sort(last32_sorted.begin(), last32_sorted.end());
    std::set<int> last32_set(last32_sorted.begin(), last32_sorted.end());
    std::set<int> uneaten_set(uneaten.begin(), uneaten.end());
    
    std::vector<int> eaten_from_last32;
    for (int x : last32_sorted) {
        if (uneaten_set.find(x) == uneaten_set.end()) eaten_from_last32.push_back(x);
    }

    if (eaten_from_last32.size() <= 1) {
        if (eaten_from_last32.size() == 1) {
            int eaten_id = eaten_from_last32[0];
            for (int i = 0; i < 32; i++) {
                if (last32_perm[i] == eaten_id) return (i > 0) ? last32_perm[i - 1] : last32_perm[0];
            }
        }
        return last32_perm[31];
    }

    int idx_i = (int)(std::lower_bound(last32_sorted.begin(), last32_sorted.end(), eaten_from_last32[0]) - last32_sorted.begin());
    int idx_j = (int)(std::lower_bound(last32_sorted.begin(), last32_sorted.end(), eaten_from_last32[1]) - last32_sorted.begin());
    if (idx_i > idx_j) std::swap(idx_i, idx_j);

    int v = idx_j * (idx_j - 1) / 2 + idx_i;

    std::vector<int> non_last32;
    non_last32.reserve(n - 32);
    for (int i = 1; i <= n; i++) {
        if (last32_set.find(i) == last32_set.end()) non_last32.push_back(i);
    }
    return (v < (int)non_last32.size()) ? non_last32[v] : non_last32[0];
}
}  // namespace sub1

// ===== subtask 2: official sol_16_opt.cpp =====
namespace sub2 {

using namespace std;

static vector<int> g_valid_masks;

static void build_masks() {
    if (!g_valid_masks.empty()) return;
    for (int i = 0; i < 512; i++) {
        // Safely exclude only mask size 8. Unlocks 503 valid combinations.
        if (__builtin_popcount(i) != 8) g_valid_masks.push_back(i);
    }
}

// DP to count unlabelled strict binary trees with edge weights >= 1
static long long dp[10][10] = {0}; 
static bool dp_built = false;

static void build_dp() {
    if (dp_built) return;
    
    // Base case: 1 internal node (both children are leaves)
    for (int b = 0; b <= 8; b++) dp[1][b] = 1;
    
    for (int n = 2; n <= 8; n++) {
        for (int b = 1; b <= 8; b++) {
            long long total = 0;
            // Iterate over size of left internal subtree
            for (int s1 = 0; s1 <= n - 1; s1++) {
                int s2 = n - 1 - s1;
                
                long long left_ways = 0;
                if (s1 == 0) left_ways = 1; 
                else for (int w = 1; w <= b; w++) left_ways += dp[s1][b - w];
                
                long long right_ways = 0;
                if (s2 == 0) right_ways = 1; 
                else for (int w = 1; w <= b; w++) right_ways += dp[s2][b - w];
                
                total += left_ways * right_ways;
            }
            dp[n][b] = total;
        }
    }
    dp_built = true;
}

static long long get_ways(int n, int b) {
    if (n == 0) return 1;
    long long res = 0;
    for (int w = 1; w <= b; w++) res += dp[n][b - w];
    return res;
}

struct TrieNode { int left = -1, right = -1; };
struct AuxNode { int left = -1, right = -1, depth = 0, leaf_rank = -1, size_internal = 0; bool is_leaf = false; };

static int g_N, g_step, g_lemon_id, g_lemon_pos;
static bool g_lemon_seen;
static vector<int> g_last_9;
static vector<TrieNode> a_trie;
static vector<AuxNode> a_aux;

static int compress_trie(int u, int depth) {
    if (depth == 9) {
        int id = a_aux.size(); a_aux.push_back(AuxNode());
        a_aux[id].is_leaf = true; a_aux[id].depth = 9; a_aux[id].size_internal = 0; return id;
    }
    if (a_trie[u].left != -1 && a_trie[u].right == -1) return compress_trie(a_trie[u].left, depth + 1);
    if (a_trie[u].left == -1 && a_trie[u].right != -1) return compress_trie(a_trie[u].right, depth + 1);
    
    int L = compress_trie(a_trie[u].left, depth + 1);
    int R = compress_trie(a_trie[u].right, depth + 1);
    
    int id = a_aux.size(); a_aux.push_back(AuxNode());
    a_aux[id].is_leaf = false; a_aux[id].depth = depth; a_aux[id].left = L; a_aux[id].right = R;
    a_aux[id].size_internal = 1 + a_aux[L].size_internal + a_aux[R].size_internal;
    return id;
}

static long long encode_node(int u, int n, int b) {
    if (n == 1) return 0;
    
    long long idx = 0;
    int L_child = a_aux[u].left;
    int R_child = a_aux[u].right;
    int actual_s1 = a_aux[L_child].size_internal;
    int actual_s2 = a_aux[R_child].size_internal;
    int actual_w1 = (actual_s1 > 0) ? (a_aux[L_child].depth - a_aux[u].depth) : 0;
    int actual_w2 = (actual_s2 > 0) ? (a_aux[R_child].depth - a_aux[u].depth) : 0;

    for (int s1 = 0; s1 <= n - 1; s1++) {
        int s2 = n - 1 - s1;
        long long L_tot = get_ways(s1, b);
        long long R_tot = get_ways(s2, b);
        
        if (s1 == actual_s1) {
            long long l_idx = 0;
            if (s1 > 0) {
                for (int w1 = 1; w1 < actual_w1; w1++) l_idx += dp[s1][b - w1];
                l_idx += encode_node(L_child, s1, b - actual_w1);
            }
            
            long long r_idx = 0;
            if (s2 > 0) {
                for (int w2 = 1; w2 < actual_w2; w2++) r_idx += dp[s2][b - w2];
                r_idx += encode_node(R_child, s2, b - actual_w2);
            }
            
            idx += l_idx * R_tot + r_idx;
            return idx;
        } else {
            idx += L_tot * R_tot;
        }
    }
    return idx;
}

static long long encode_full_tree(int root_id) {
    long long idx = 0;
    int r_d = a_aux[root_id].depth;
    for (int d = 0; d < r_d; d++) idx += dp[8][8 - d];
    idx += encode_node(root_id, 8, 8 - r_d);
    return idx;
}

string init(int subtask, int n, vector<int> p) {
    build_masks(); build_dp();
    g_N = n; g_step = 0; g_lemon_id = -1; g_lemon_pos = -1; g_lemon_seen = false; g_last_9.clear();
    a_trie.assign(1, TrieNode()); a_aux.clear();

    int xor_sum = 0;
    for (int i = n - 8; i <= n; i++) { g_last_9.push_back(p[i]); xor_sum ^= p[i]; }
    vector<int> sorted_9 = g_last_9; sort(sorted_9.begin(), sorted_9.end());

    for (int val : sorted_9) {
        int u = 0;
        for (int b = 8; b >= 0; b--) {
            int bit = (val >> b) & 1;
            if (bit == 0) { if (a_trie[u].left == -1) { a_trie[u].left = a_trie.size(); a_trie.push_back(TrieNode()); } u = a_trie[u].left; }
            else { if (a_trie[u].right == -1) { a_trie[u].right = a_trie.size(); a_trie.push_back(TrieNode()); } u = a_trie[u].right; }
        }
    }
    
    int root_id = compress_trie(0, 0);
    
    // OPTIMIZATION 1: Keep only the lower 8 bits of the XOR
    int xor8 = xor_sum & 255;
    
    long long tree_index = encode_full_tree(root_id);
    long long V = tree_index * 256LL + xor8;
    
    // OPTIMIZATION 2: Variable length bitstring
    long long map_val = V + 1;
    string B = "";
    bool found_msb = false;
    for (int i = 35; i >= 0; i--) { 
        if ((map_val >> i) & 1) {
            if (!found_msb) found_msb = true; // Drop leading '1'
            else B += '1';
        } else {
            if (found_msb) B += '0';
        }
    }
    return B;
}

bool receive_fruit(int id, bool is_lemon) {
    int pos = g_step++;
    if (pos < g_N - 9) {
        if (is_lemon) { g_lemon_seen = true; g_lemon_id = id; g_lemon_pos = pos; }
        return false; 
    }
    if (g_lemon_seen && g_lemon_pos < g_N - 9) {
        vector<int> sorted_9 = g_last_9; sort(sorted_9.begin(), sorted_9.end());
        int rank = find(sorted_9.begin(), sorted_9.end(), id) - sorted_9.begin();
        return ((g_valid_masks[g_lemon_id - 1] >> rank) & 1); 
    }
    return !is_lemon; 
}

// ==========================================
// BOB'S STATE & LOGIC
// ==========================================
static vector<AuxNode> b_aux;
static int b_leaf_counter;

static int decode_node(int n, int b, long long idx, int current_depth) {
    int u = b_aux.size(); b_aux.push_back(AuxNode());
    b_aux[u].depth = current_depth;
    
    if (n == 1) {
        b_aux[u].is_leaf = false; b_aux[u].size_internal = 1;
        
        int L = b_aux.size(); b_aux.push_back(AuxNode());
        b_aux[L].is_leaf = true; b_aux[L].depth = 9; b_aux[L].leaf_rank = b_leaf_counter++;
        
        int R = b_aux.size(); b_aux.push_back(AuxNode());
        b_aux[R].is_leaf = true; b_aux[R].depth = 9; b_aux[R].leaf_rank = b_leaf_counter++;
        
        b_aux[u].left = L; b_aux[u].right = R;
        return u;
    }
    
    b_aux[u].is_leaf = false; b_aux[u].size_internal = n;
    
    int target_s1 = -1;
    long long l_idx = 0, r_idx = 0, R_tot = 0;
    
    for (int s1 = 0; s1 <= n - 1; s1++) {
        int s2 = n - 1 - s1;
        long long L_t = get_ways(s1, b);
        long long R_t = get_ways(s2, b);
        
        if (idx < L_t * R_t) {
            target_s1 = s1; R_tot = R_t;
            l_idx = idx / R_t; r_idx = idx % R_t;
            break;
        } else {
            idx -= L_t * R_t;
        }
    }
    
    int s2 = n - 1 - target_s1;
    
    // Decode Left Child
    if (target_s1 == 0) {
        int L = b_aux.size(); b_aux.push_back(AuxNode());
        b_aux[L].is_leaf = true; b_aux[L].depth = 9; b_aux[L].leaf_rank = b_leaf_counter++;
        b_aux[u].left = L;
    } else {
        int w1 = 1;
        while (w1 <= b) {
            if (l_idx < dp[target_s1][b - w1]) break;
            l_idx -= dp[target_s1][b - w1];
            w1++;
        }
        b_aux[u].left = decode_node(target_s1, b - w1, l_idx, current_depth + w1);
    }
    
    // Decode Right Child
    if (s2 == 0) {
        int R = b_aux.size(); b_aux.push_back(AuxNode());
        b_aux[R].is_leaf = true; b_aux[R].depth = 9; b_aux[R].leaf_rank = b_leaf_counter++;
        b_aux[u].right = R;
    } else {
        int w2 = 1;
        while (w2 <= b) {
            if (r_idx < dp[s2][b - w2]) break;
            r_idx -= dp[s2][b - w2];
            w2++;
        }
        b_aux[u].right = decode_node(s2, b - w2, r_idx, current_depth + w2);
    }
    
    return u;
}

static int decode_full_tree(long long idx) {
    int r_d = 0;
    while (r_d <= 8) {
        if (idx < dp[8][8 - r_d]) break;
        idx -= dp[8][8 - r_d];
        r_d++;
    }
    return decode_node(8, 8 - r_d, idx, r_d);
}

// Helps determine MSB deduction when Aux root diverges at bit 8
static int count_leaves(int u) {
    if (b_aux[u].is_leaf) return 1;
    return count_leaves(b_aux[u].left) + count_leaves(b_aux[u].right);
}

int answer(int subtask, int n, string b, vector<int> uneaten) {
    build_masks(); build_dp();
    
    // Inverse the variable-length bitstring
    long long map_val = 1;
    for (char c : b) {
        map_val = (map_val << 1) | (c - '0');
    }
    long long V = map_val - 1;
    
    long long tree_index = V / 256LL;
    int expected_xor_8bit = V % 256;
    
    vector<int> E; int xor_e = 0, p_idx = 1;
    for (int i = 1; i <= n; i++) {
        if (p_idx < (int)uneaten.size() && uneaten[p_idx] == i) p_idx++;
        else { E.push_back(i); xor_e ^= i; }
    }
    
    b_aux.clear(); b_leaf_counter = 0;
    int root_id = decode_full_tree(tree_index);
    
    // Fallback: Lemon is in the tail (we ate 8 other fruits)
    if (E.size() == 8) {
        int L_msb = 0;
        
        
        // If segment tree does not split at MSB, all items (including the Lemon) share the same MSB as the eaten fruits.
        if (b_aux[root_id].depth > 0) {
            L_msb = (E[0] >> 8) & 1;
        } 
        // If it DOES split at MSB, infer Lemon's side mathematically via population counts
        else {
            int c0 = 0;
            for (int x : E) {
                if (((x >> 8) & 1) == 0) c0++;
            }
            int S_L = count_leaves(b_aux[root_id].left);
            L_msb = (S_L > c0) ? 0 : 1;
        }
        
        int L_lower = expected_xor_8bit ^ (xor_e & 255);
        return (L_msb << 8) | L_lower;
    }
    
    // Normal routing via subset paths
    int missing_mask = 0;
    for (int x : E) {
        int curr = root_id;
        while (!b_aux[curr].is_leaf) {
            int split_bit = 8 - b_aux[curr].depth;
            if (((x >> split_bit) & 1) == 0) curr = b_aux[curr].left;
            else curr = b_aux[curr].right;
        }
        missing_mask |= (1 << b_aux[curr].leaf_rank);
    }
    
    for (int i = 0; i < (int)g_valid_masks.size(); i++) if (g_valid_masks[i] == missing_mask) return i + 1; 
    return 1; 
}
}  // namespace sub2

// ===== subtask 3: official sol_17_opt.cpp =====
namespace sub3 {

using namespace std;

// ==========================================
// SHARED UTILITIES
// ==========================================

static int gcd(int a, int b) {
    while (b) { a %= b; swap(a, b); }
    return a;
}

static vector<int> g_valid_masks;

static void build_masks() {
    if (!g_valid_masks.empty()) return;
    for (int i = 0; i < 512; i++) {
        int c = __builtin_popcount(i);
        // Exclude 8 to protect the fallback signal "Lemon is in T U P" (Y=17)
        // Exclude 9 to strictly guarantee Y <= 17 during normal encoding
        if (c != 8 && c != 9) {
            g_valid_masks.push_back(i);
        }
    }
}

static int pair_id[9][505];
static int pair_elements[9][255][2];
static bool families_built = false;

static void build_families(int n) {
    if (families_built) return;
    vector<int> k_vals;
    
    // Insert user's requested superincreasing k values
    int preferred_k[] = {1, 3, 7, 13, 27, 53, 107, 213};
    for (int k : preferred_k) {
        if (gcd(k, n) == 1) k_vals.push_back(k);
    }
    
    // Fill up to 9 valid coprime k's dynamically just in case
    int cur_k = 1;
    while (k_vals.size() < 9) {
        if (gcd(cur_k, n) == 1) {
            bool used = false;
            for (int x : k_vals) if (x == cur_k) used = true;
            if (!used) k_vals.push_back(cur_k);
        }
        cur_k++;
    }

    for (int f = 0; f < 9; f++) {
        // Family 0: k=1, S=0. Family 1: k=1, S=1. Families 2..8: k=k[1..7], S=0.
        int k = (f == 1) ? k_vals[0] : k_vals[(f == 0) ? 0 : f - 1];
        int S = (f == 1) ? 1 : 0;
        
        for (int m = 0; m < n / 2; m++) {
            int u = (S + 2LL * m * k) % n;
            int v = (S + (2LL * m + 1) * k) % n;
            pair_elements[f][m][0] = u;
            pair_elements[f][m][1] = v;
            pair_id[f][u] = m;
            pair_id[f][v] = m;
        }
    }
    families_built = true;
}

// ==========================================
// ALICE'S STATE & LOGIC
// ==========================================

static int g_N;
static int g_f;
static set<int> g_T;
static set<int> g_P;
static vector<int> g_sorted_pairs;

static bool g_seen_lemon;
static bool g_lemon_in_TP;
static int g_lemon_id;
static int g_pos;
static int g_mask;

string init(int subtask, int n, vector<int> p) {
    build_masks(); 
    build_families(n);
    g_N = n;
    g_pos = 0;
    g_seen_lemon = false;
    g_lemon_in_TP = false;
    g_lemon_id = -1;
    g_T.clear(); g_P.clear(); g_sorted_pairs.clear();

    vector<int> T_vec;
    // p is 1-indexed (padded with 0 at the start)
    for (int i = n - 9 + 1; i <= n; i++) {
        T_vec.push_back(p[i] - 1); // map to 0-based
        g_T.insert(p[i] - 1);
    }

    // 1. Find a valid pairing family
    g_f = 0;
    for (int f = 0; f < 9; f++) {
        set<int> pids;
        bool ok = true;
        for (int x : T_vec) {
            if (pids.count(pair_id[f][x])) { ok = false; break; }
            pids.insert(pair_id[f][x]);
        }
        if (ok) { g_f = f; break; }
    }

    // 2. Resolve P set and sort the pairs to synchronize with Bob
    for (int x : T_vec) {
        int pid = pair_id[g_f][x];
        g_sorted_pairs.push_back(pid);
        int u = pair_elements[g_f][pid][0];
        int v = pair_elements[g_f][pid][1];
        if (u == x) g_P.insert(v);
        else g_P.insert(u);
    }
    sort(g_sorted_pairs.begin(), g_sorted_pairs.end());

    // 3. Variable-length encoding of the family ID (length <= 3)
    long long map_val = g_f + 1;
    string B = "";
    bool found_msb = false;
    for (int i = 3; i >= 0; i--) { 
        if ((map_val >> i) & 1) {
            if (!found_msb) found_msb = true; // Drop leading '1'
            else B += '1';
        } else {
            if (found_msb) B += '0';
        }
    }
    return B;
}

bool receive_fruit(int id, bool is_lemon) {
    int x = id - 1; // map 1-indexed id down to 0-based for logic
    bool in_T = g_T.count(x);
    bool in_P = g_P.count(x);
    
    // If we've hit the tail fruits and haven't seen the lemon yet, 
    // it unequivocally guarantees the lemon is in T.
    if (g_pos == g_N - 9 && !g_seen_lemon) {
        g_lemon_in_TP = true;
    }
    g_pos++;
    
    if (is_lemon) {
        g_seen_lemon = true;
        g_lemon_id = x;
        if (in_T || in_P) {
            g_lemon_in_TP = true;
        } else {
            // Lemon outside T U P. Compute target rank among valid fruits
            int rank = 0;
            for (int i = 0; i < g_N; i++) {
                if (g_T.count(i) || g_P.count(i)) continue;
                if (i == x) break;
                rank++;
            }
            g_mask = g_valid_masks[rank];
        }
        return false; // Contestant must not eat the lemon
    }
    
    if (g_lemon_in_TP) {
        // CASE 1: Lemon in T U P. Eat all 17 OTHER fruits in T U P.
        if (in_T || in_P) return true;
        return false;
    } else {
        // CASE 2: Lemon outside. Eat all of P, and a mapped subset of T.
        if (in_P) return true;
        
        if (in_T) {
            int pid = pair_id[g_f][x];
            int bit_idx = -1;
            for (int i = 0; i < 9; i++) {
                if (g_sorted_pairs[i] == pid) { bit_idx = i; break; }
            }
            return (g_mask >> bit_idx) & 1;
        }
        return false;
    }
}

// ==========================================
// BOB'S STATE & LOGIC
// ==========================================

int answer(int subtask, int n, string b, vector<int> uneaten) {
    build_masks(); 
    build_families(n);
    
    // 1. Decode family ID from variable-length bitstring
    long long map_val = 1;
    for (char c : b) {
        map_val = (map_val << 1) | (c - '0');
    }
    int f = map_val - 1;
    
    // 2. Identify all missing fruits (0-indexed)
    set<int> eaten;
    for (int i = 0; i < n; i++) eaten.insert(i);
    for (int id : uneaten) eaten.erase(id - 1);
    
    int eaten_count[255] = {0};
    for (int x : eaten) eaten_count[pair_id[f][x]]++;
    
    int c2 = 0, c1 = 0;
    for (int i = 0; i < n / 2; i++) {
        if (eaten_count[i] == 2) c2++;
        else if (eaten_count[i] == 1) c1++;
    }
    
    // 3. CASE 1 Check: Lemon was in T U P
    // This state is impossible to accidentally hit in Case 2 due to exclusions of popcount 8 and 9.
    if (c2 == 8 && c1 == 1) {
        for (int i = 0; i < n / 2; i++) {
            if (eaten_count[i] == 1) {
                int u = pair_elements[f][i][0];
                int v = pair_elements[f][i][1];
                if (!eaten.count(u)) return u + 1; // shift back up to 1-index
                if (!eaten.count(v)) return v + 1;
            }
        }
    }
    
    // 4. CASE 2: Reconstruct the Mask and target Rank
    vector<int> sp;
    for (int i = 0; i < n / 2; i++) {
        if (eaten_count[i] >= 1) sp.push_back(i);
    }
    sort(sp.begin(), sp.end()); // Automatically sorted by pair ID, syncing with Alice
    
    int mask = 0;
    for (int i = 0; i < 9; i++) {
        if (eaten_count[sp[i]] == 2) {
            mask |= (1 << i);
        }
    }
    
    int rank = -1;
    for (int i = 0; i < (int)g_valid_masks.size(); i++) {
        if (g_valid_masks[i] == mask) {
            rank = i;
            break;
        }
    }
    
    // 5. Build T U P set dynamically
    set<int> TP;
    for (int pid : sp) {
        TP.insert(pair_elements[f][pid][0]);
        TP.insert(pair_elements[f][pid][1]);
    }
    
    // 6. Navigate to the absolute ID using the rank among remaining candidates
    for (int i = 0; i < n; i++) {
        if (TP.count(i)) continue;
        if (rank == 0) return i + 1; // shift back up to 1-index
        rank--;
    }
    
    return 1; // Fallback
}
}  // namespace sub3

static int g_subtask = 3;

std::string init(int subtask, int n, std::vector<int> p) {
    g_subtask = subtask;
    if (subtask == 1) return sub1::init(subtask, n, p);
    if (subtask == 2) return sub2::init(subtask, n, p);
    return sub3::init(subtask, n, p);
}

bool receive_fruit(int id, bool is_lemon) {
    if (g_subtask == 1) return sub1::receive_fruit(id, is_lemon);
    if (g_subtask == 2) return sub2::receive_fruit(id, is_lemon);
    return sub3::receive_fruit(id, is_lemon);
}

int answer(int subtask, int n, std::string b, std::vector<int> uneaten) {
    if (subtask == 1) return sub1::answer(subtask, n, b, uneaten);
    if (subtask == 2) return sub2::answer(subtask, n, b, uneaten);
    return sub3::answer(subtask, n, b, uneaten);
}
