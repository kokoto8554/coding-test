#include <iostream>
#include <vector>
using namespace std;

int main() {
    // 여기에 코드
    vector<int> v;
    int x;
    while (cin >> x && x != 0){
        v.push_back(x);
    }

    cout << v.size() << "\n";
    
    for (int i = (int)v.size() -1 ; i >= 0  ; i--) cout << v[i] << " "; 

    return 0;
}
