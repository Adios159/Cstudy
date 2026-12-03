#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ifstream fin("blist.in");
    ofstream fout("blist.out");

    int n;
    fin >> n;

    vector<int> buckets_at_time(1001, 0);
    for (int i = 0; i < n; ++i) {
        int s, t, b;
        fin >> s >> t >> b;
        for (int time = s; time <= t; ++time) {
            buckets_at_time[time] += b;
        }
    }

    int max_buckets = 0;
    for (int time = 1; time <= 1000; ++time) {
        max_buckets = max(max_buckets, buckets_at_time[time]);
    }

    fout << max_buckets << "\n";
    return 0;
}