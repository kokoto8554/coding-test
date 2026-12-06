#include <iostream>
#include <vector>
using namespace std;

int main() {
    // 여기에 코드
    int N;
    cin >> N;
    vector<int> a, b;
    int x;
    for (int i = 0 ; i < N; i++)
    {
        cin >> x;
        a.push_back(x);
    }
    for (int i = 0 ; i < N; i++)
    {
        cin >> b[i];
    }
    for (int i = 0 ; i < N; i++)
    {
        cout << a[i]+b[i] << " ";
    }
    return 0;
}
