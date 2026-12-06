#include <iostream>
using namespace std;

int main() {
    // 여기에 코드
    int N;
    int sum = 0;
    cin >> N;
    for (int i = 0 ; i < N; i++) 
    {
        int x; 
        cin >> x; 
        sum += x;
    } 
    cout << sum << '\n';
    return 0;
}
