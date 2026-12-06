#include <iostream>
#include <vector>
using namespace std;

int main() {
    // 여기에 코드
    int N;
    cin >> N;
    vector<int> v(N);
    for (int i = 0; i < N; i++)
    {
        cin >> v[i];
    }

    int tmp = v[0];
    v[0] = v[N-1];
    v[N-1] = tmp;

    for (int i = 0; i < N; i++) cout << v[i] << " ";
    return 0;
}
