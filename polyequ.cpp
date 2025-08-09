#include <bits/stdc++.h>
##include "json.hpp" // nlohmann/json library

using namespace std;
using json = nlohmann::json;

int digit_value(char ch) {
    if (ch >= '0' && ch <= '9') return ch - '0';
    if (ch >= 'A' && ch <= 'Z') return 10 + (ch - 'A');
    if (ch >= 'a' && ch <= 'z') return 10 + (ch - 'a');
    return -1;
}

long long parse_int_in_base(const string &s, int base) {
    long long val = 0;
    for (char ch : s) {
        int d = digit_value(ch);
        if (d < 0 || d >= base) throw runtime_error("Invalid digit for base");
        val = val * base + d;
    }
    return val;
}

long double decode_y(const string &base_str, const string &val_str) {
    int base = stoi(base_str);
    return (long double)parse_int_in_base(val_str, base);
}

array<long double,3> solve3(array<array<long double,3>,3> M, array<long double,3> Y) {
    for (int col=0; col<3; col++) {
        int sel = col;
        for (int i=col; i<3; i++)
            if (fabsl(M[i][col]) > fabsl(M[sel][col])) sel = i;
        swap(M[sel], M[col]);
        swap(Y[sel], Y[col]);
        long double div = M[col][col];
        for (int j=col; j<3; j++) M[col][j] /= div;
        Y[col] /= div;
        for (int i=0; i<3; i++) {
            if (i == col) continue;
            long double factor = M[i][col];
            for (int j=col; j<3; j++) M[i][j] -= factor * M[col][j];
            Y[i] -= factor * Y[col];
        }
    }
    return {Y[0], Y[1], Y[2]};
}

int main() {
    ifstream in("input.json");
    if (!in) {
        cerr << "Cannot open input.json\n";
        return 1;
    }
    
    json j;
    in >> j;

    vector<long double> xs, ys;

    for (auto &el : j.items()) {
        const string &key = el.key();
        if (key == "keys") continue;
        long double x = stold(key);
        string base_str = el.value()["base"].get<string>();
        string val_str  = el.value()["value"].get<string>();
        long double y = decode_y(base_str, val_str);
        xs.push_back(x);
        ys.push_back(y);
    }

    // Sort points by x to ensure order
    vector<pair<long double,long double>> points;
    for (size_t i=0; i<xs.size(); i++) points.push_back({xs[i], ys[i]});
    sort(points.begin(), points.end());

    // Build system with first 3 points
    array<array<long double,3>,3> M;
    array<long double,3> Y;
    for (int i=0; i<3; i++) {
        long double x = points[i].first;
        M[i][0] = x*x;
        M[i][1] = x;
        M[i][2] = 1.0L;
        Y[i] = points[i].second;
    }

    auto sol = solve3(M, Y);
    cout << fixed << setprecision(10) << (double)sol[2] << "\n";
}
