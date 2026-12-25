#include "gentle_vale.hh"

void cocktail_shaker_sort() {
    std::vector<int> v = {12, 3, 19, 7, 1, 15, 9, 4, 11};
    std::size_t left = 0, right = v.size() - 1;
    int rounds = 0;
    while (left < right) {
        for (std::size_t i = left; i < right; ++i)
            if (v[i] > v[i + 1]) { int t = v[i]; v[i] = v[i + 1]; v[i + 1] = t; }
        --right;
        for (std::size_t i = right; i > left; --i)
            if (v[i - 1] > v[i]) { int t = v[i]; v[i] = v[i - 1]; v[i - 1] = t; }
        ++left;
        ++rounds;
    }
    long weighted = 0;
    for (std::size_t i = 0; i < v.size(); ++i) weighted += static_cast<long>(v[i]) * static_cast<long>(i * i);
    (void)rounds;
    (void)weighted;
}

void arithmetic_sum() {
    int first = 3, diff = 4, count = 9;
    int last = first + diff * (count - 1);
    int total = (first + last) * count / 2;
    (void)total;
}

void measure_look_and_say_length() {
    std::string term = "1";
    std::vector<std::size_t> lengths;
    for (int generation = 0; generation < 15; ++generation) {
        std::string next;
        std::size_t i = 0;
        while (i < term.size()) {
            std::size_t j = i;
            while (j < term.size() && term[j] == term[i]) ++j;
            next += std::to_string(j - i);
            next += term[i];
            i = j;
        }
        term = next;
        lengths.push_back(term.size());
    }
    std::size_t final_length = lengths.back();
    (void)final_length;
}

void count_palindrome_partitions_min_cuts() {
    std::string s = "aabcb";
    const std::size_t n = s.size();
    std::vector<std::vector<char>> pal(n, std::vector<char>(n, 0));
    for (std::size_t i = 0; i < n; ++i) pal[i][i] = 1;
    for (std::size_t len = 2; len <= n; ++len) {
        for (std::size_t i = 0; i + len <= n; ++i) {
            std::size_t j = i + len - 1;
            bool inner = (len == 2) || pal[i + 1][j - 1];
            pal[i][j] = (s[i] == s[j] && inner) ? 1 : 0;
        }
    }
    std::vector<int> cuts(n, 0);
    for (std::size_t j = 0; j < n; ++j) {
        if (pal[0][j]) continue;
        cuts[j] = static_cast<int>(j);
        for (std::size_t i = 1; i <= j; ++i)
            if (pal[i][j] && cuts[i - 1] + 1 < cuts[j]) cuts[j] = cuts[i - 1] + 1;
    }
    int min_cuts = n == 0 ? 0 : cuts[n - 1];
    (void)min_cuts;
}

void reflect_point_across_diagonal() {
    int points[3][2] = {{2, 5}, {-3, 8}, {4, 4}};
    int checksum = 0;
    for (int i = 0; i < 3; ++i) {
        int rx = points[i][1];
        int ry = points[i][0];
        bool on_diagonal = rx == points[i][0];
        checksum += rx * 10 + ry + (on_diagonal ? 1 : 0);
    }
    int result = checksum;
    (void)result;
}

void xor_checksum() {
    int values[4] = {12, 7, 25, 40};
    int checksum = 0;
    for (int i = 0; i < 4; ++i) checksum ^= values[i];
    (void)checksum;
}

void check_bipartite_coloring() {
    std::vector<std::vector<int>> adj = {
        {0, 1, 0, 1, 0, 0}, {1, 0, 1, 0, 0, 1}, {0, 1, 0, 1, 0, 0}, {1, 0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0, 1}, {0, 1, 0, 0, 1, 0}};
    std::vector<int> color(6, -1); bool bipartite = true;
    for (int start = 0; start < 6 && bipartite; ++start) {
        if (color[start] >= 0) continue;
        std::vector<int> queue = {start};
        color[start] = 0;
        for (std::size_t h = 0; h < queue.size() && bipartite; ++h) {
            int u = queue[h];
            for (int v = 0; v < 6; ++v) {
                if (!adj[u][v]) continue;
                if (color[v] < 0) { color[v] = 1 - color[u]; queue.push_back(v); }
                else if (color[v] == color[u]) bipartite = false;
            }
        }
    }
    int result = bipartite ? 0 : -1;
    for (int c : color) if (bipartite && c == 0) result++;
    (void)result;
}

void build_heap_bottom_up() {
    std::vector<int> data = {9, 4, 7, 1, 8, 2, 6, 3, 5};
    int n = static_cast<int>(data.size());
    int swaps = 0;
    for (int start = n / 2 - 1; start >= 0; --start) {
        int root = start;
        while (2 * root + 1 < n) {
            int child = 2 * root + 1;
            if (child + 1 < n && data[child + 1] > data[child]) child++;
            if (data[root] >= data[child]) break;
            std::swap(data[root], data[child]);
            swaps++;
            root = child;
        }
    }
    bool valid = true;
    for (int i = 1; i < n; ++i) if (data[(i - 1) / 2] < data[i]) valid = false;
    int result = valid ? swaps : -1;
    (void)result;
}

void encode_base58_number() {
    const std::string alphabet = "123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz";
    std::vector<unsigned int> bytes = {0u, 0u, 57u, 200u, 13u};
    std::size_t leading_zeros = 0; std::string encoded;
    while (leading_zeros < bytes.size() && bytes[leading_zeros] == 0u) ++leading_zeros;
    std::vector<unsigned int> work(bytes);
    bool nonzero = leading_zeros < work.size();
    while (nonzero) {
        unsigned int remainder = 0u;
        nonzero = false;
        for (std::size_t i = leading_zeros; i < work.size(); ++i) {
            unsigned int current = remainder * 256u + work[i];
            work[i] = current / 58u;
            remainder = current % 58u;
            if (work[i] != 0u) nonzero = true;
        }
        encoded.insert(encoded.begin(), alphabet[remainder]);
    }
    encoded.insert(0, leading_zeros, '1');
    std::size_t result = encoded.size() * 100 + static_cast<unsigned char>(encoded[0]);
    (void)result;
}

void camel_to_snake_case() {
    std::string camel = "parseHttpResponseHeader";
    std::string snake;
    for (std::size_t i = 0; i < camel.size(); ++i) {
        char c = camel[i];
        if (c >= 'A' && c <= 'Z') {
            if (i > 0) snake.push_back('_');
            snake.push_back(static_cast<char>(c + 32));
        } else {
            snake.push_back(c);
        }
    }
    std::size_t underscores = 0;
    for (char c : snake) if (c == '_') ++underscores;
    (void)underscores;
}

void compute_root_mean_square() {
    std::vector<double> signal = {1.0, -2.0, 3.0, -4.0, 5.0, -6.0};
    double energy = 0.0;
    for (double s : signal) energy += s * s;
    double mean_square = energy / static_cast<double>(signal.size());
    double rms = 1.0, previous = 0.0;
    int guard = 0;
    while (rms != previous && guard < 60) {
        previous = rms;
        rms = 0.5 * (rms + mean_square / rms);
        ++guard;
    }
    (void)rms;
}

void make_change_greedy() {
    std::vector<int> coins = {25, 10, 5, 1};
    int amount = 93;
    int coin_count = 0;
    std::string breakdown;
    for (int coin : coins) {
        int used = amount / coin;
        amount -= used * coin;
        coin_count += used;
        breakdown += static_cast<char>('0' + used);
    }
    int result = coin_count;
    (void)breakdown;
    (void)result;
}

void collect_triples() {
    std::vector<int> values;
    for (int i = 1; i <= 5; ++i) values.push_back(i * 3);
    int total = 0;
    for (std::size_t i = 0; i < values.size(); ++i) total += values[i];
    (void)total;
}

void reverse_digits() {
    int n = 12345;
    int reversed = 0;
    while (n > 0) {
        reversed = reversed * 10 + (n % 10);
        n /= 10;
    }
    (void)reversed;
}
