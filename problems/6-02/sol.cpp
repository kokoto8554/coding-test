#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    // 여기에 코드
    int N;
    cin >> N;
    vector<int> v(N);

    for (int& x : v) cin >> x;

    sort(v.begin(), v.end(), greater<int>());

    for (int x : v) cout << x << " ";

    return 0;
}
