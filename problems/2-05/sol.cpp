#include <iostream>
using namespace std;

int main() {
    // 여기에 코드
    int N;
    int sum = 0;

    cin >> N;
    for (int i = 1; i <= N; i++)
    {
        sum += i;
    }
    cout << sum << "\n"
;    return 0;
}
