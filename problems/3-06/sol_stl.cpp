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

    swap(v[0], v[N-1]);

    for (int i = 0; i < N; i++) cout << v[i] << " ";
    return 0;
}
