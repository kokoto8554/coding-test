#include <iostream>
#include <string>
using namespace std;

int main() {
    // 여기에 코드
    string s;
    cin >> s;
    for (int i = (int)s.size()-1 ; i >= 0 ; i--)
    {
        cout << s[i];
    }
    return 0;
}
