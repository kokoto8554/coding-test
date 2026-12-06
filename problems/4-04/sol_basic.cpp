#include <iostream>
#include <string>
using namespace std;

int main() {
    // 여기에 코드
    string s;
    cin >> s;
    int cnt = 0;
    for (int i = 0; i < s.size() ; i ++)
    {
        if (s[i] == 'a') cnt++;
    }
    cout << cnt;

    return 0;
}
