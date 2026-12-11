#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 여기에 코드
    int cnt[26] = {0};
    string s;
    cin >> s;

    for (int i = 0; i < s.size(); i++)
    {
        char c = s[i];
        cnt[c -'a']++;
    }

    int best = 0;

    for (int i = 1; i < 26; i++)
    {
        if (cnt[best] < cnt[i]) best = i;
    }

    cout << (char)('a' + best) << " " << cnt[best];
    return 0;
}
