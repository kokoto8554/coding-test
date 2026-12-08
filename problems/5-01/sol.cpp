#include <iostream>
#include <string>
#include <vector>
using namespace std;

// 여기에 struct 만들기
struct Student {
    string name;
    int score;
};

int main() {
    // 여기에 코드
    Student s;
    cin >> s.name >> s.score;

    cout << s.name << " " << s.score;
    return 0;
}
