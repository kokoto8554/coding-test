#include <iostream>
#include <string>
#include <vector>
using namespace std;

// 여기에 struct 만들기
struct Rect {
    int w;
    int h;
};

int main() {
    // 여기에 코드
    Rect r;
    cin >> r.w >> r.h;
    cout << r.w * r.h;
    return 0;
}
