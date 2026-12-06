#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    // 여기에 코드
    int N;
    cin >> N;
    vector<int> a(N);
    for (int i = 0 ; i < N; i++) cin >> a[i];
    for (int i = N-1; i >= 0 ; i--) cout << a[i] << " ";

    return 0;
}
