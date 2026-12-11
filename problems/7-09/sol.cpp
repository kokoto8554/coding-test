#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 여기에 코드
    long long N;
    cin >> N;

    int cnt[101] = {0};

    for (int i = 0 ; i < N; i++)
    {
        int x; 
        cin >> x; 
        cnt[x]++;
    }

    int mini = 0;

    for (int i = 1; i <= 100; i++)
    {
        if (cnt[i] == 0) continue;

        if (mini == 0) 
        {
            mini = i;
        }
        else if(cnt[mini] > cnt[i])
        {
            mini = i;
        }
    }

    cout << mini << " " << cnt[mini];

    return 0;
}
