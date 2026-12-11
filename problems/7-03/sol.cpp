#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// 여기에 struct 만들기
struct Coord{
    long long x;
    long long y;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    cin >> N;
    vector<Coord> v(N);

    for (Coord& c : v) cin >> c.x >> c.y;

    sort(v.begin(), v.end(), [](Coord a, Coord b){
        if(a.x == b.x) return a.y < b.y;
        return a.x < b.x;
    });

    for (const Coord& c : v) cout << c.x << " " << c.y << '\n'; 
    return 0;
}
