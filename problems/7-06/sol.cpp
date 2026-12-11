#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 여기에 코드
    int cnt[10] = {0};
    int N;
    cin >> N;

    for (int i = 0; i < N; i++)
    {   
        int x;
        cin >> x;
        cnt[x]++; 
    }

    for (int i = 0; i < 10 ; i++)
    {
        cout << cnt[i] << " ";
    }
    return 0;
}
