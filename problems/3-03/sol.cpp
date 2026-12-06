#include <iostream>
#include <vector>
using namespace std;

int main() {
    // 여기에 코드
    int N, X;
    cin >> N >> X;
    vector<int> a(N);

    bool first = true;

    for (int i = 0; i < N; i++)
    {
        if (a[i] < X)
        {
            if (!first) cout << " ";
            cout << a[i];
            first = false;
        }
    }

    return 0;
}
