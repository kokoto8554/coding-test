#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    // 여기에 코드
    string s;
    getline(cin, s);
    cout << (int)s.size() - count(s.begin(), s.end(),' ') ;
    return 0;
}
