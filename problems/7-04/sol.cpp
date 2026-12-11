#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 여기에 코드
    int N;
    cin >> N;

    vector<string> v(N);

    for (string& s : v) cin >> s;
    sort(v.begin(), v.end(), [](const string& a, const string& b){
        if (a.size() == b.size()) return a < b;
        return a.size() < b.size();
    });

    for (const string& s : v) cout << s << '\n';
    return 0;
}


