#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <vector>

using namespace std;

int main() {
    ifstream fin("blocks.in");
    ofstream fout("blocks.out");

    int N;
    fin >> N;

    vector<int> total(26, 0);

    for (int i = 0; i < N; i++) {
        string w1, w2;
        fin >> w1 >> w2;

        vector<int> cnt1(26, 0), cnt2(26, 0);
        for (char c : w1) cnt1[c - 'a']++;
        for (char c : w2) cnt2[c - 'a']++;

        for (int j = 0; j < 26; j++) {
            total[j] += max(cnt1[j], cnt2[j]);
        }
    }

    for (int j = 0; j < 26; j++) {
        fout << total[j] << "\n";
    }

    return 0;
}