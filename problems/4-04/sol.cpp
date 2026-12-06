#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    // 여기에 코드
    string s;
    cin >> s;
    
    cout << count(s.begin(), s.end(),'a');
    

    return 0;
}
