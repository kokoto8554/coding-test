#include <iostream>
using namespace std;

int main() {
    // 여기에 코드
    int N;
    cin >> N; 

    for (int i = 1; i <= N ; i++)
    {
        if (i%2 == 0) cout << i << " ";
    }
    return 0;
}
