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

    int mx = *max_element(a.begin(), a.end());
    int mi = *min_element(a.begin(), a.end());
    
    cout << mi << " " << mx << "\n";
    return 0;
}


//vector -> max 