#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// 여기에 struct 만들기
struct product{
    string name;
    long long price;
};

int main() {
    // 여기에 코드
    int N;
    cin >> N;
    vector<product> v(N);

    for (product& p : v) cin >> p.name >> p.price;

    sort(v.begin(), v.end(), [](const product& a, const product& b) {
        if(a.price != b.price) return a.price < b.price;
        return a.name < b.name ;
    });

    for (product p : v) cout << p.name << " " << p.price << '\n';
    return 0;
}
