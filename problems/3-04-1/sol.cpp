#include <iostream>
#include <vector>
using namespace std;

int main() {
    // 여기에 코드
    vector<int> v;
    int x;
    int sum = 0;
    while (cin >> x && x != -1)
    {
        v.push_back(x);
        sum += x;
    }

    cout << v.size() << "\n" << sum << "\n";
    for (int i = (int)v.size()-1; i >= 0; i--) cout << v[i] << " ";
    return 0;
}
