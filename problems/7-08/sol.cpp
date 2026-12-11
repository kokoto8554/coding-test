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
    int cnt[1001] = {0};

    int best = 1;

    for (int i = 0; i < N; i++)
    {
        int x;
        cin >> x;
        cnt[x]++;
    }

    for (int i = 1; i < 1001; i++)
    {
        if (cnt[best] <= cnt[i]) best = i;
    }
    cout << best << " " << cnt[best];


    return 0;
}
