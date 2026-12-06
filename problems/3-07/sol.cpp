#include <iostream>
#include <vector>
using namespace std;

int main() {
    // 여기에 코드
    int N;
    cin >> N;
    vector<int> v(N);
    int cnt=0 , st;

    for (int i = 0 ; i < N; i++)
    {
        cin >> v[i];
    }

    st = v[N-1];

    for (int i = 0 ; i < N; i++)
    {
        if(v[i] > st) cnt++;
    }
    cout << cnt;

    return 0;
}
