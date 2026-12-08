#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// 여기에 struct 만들기
struct Student{
    string name;
    int score;
};
// 여기에 비교 함수 cmp 만들기
bool cmp (Student a, Student b)
{
    if (a.score != b.score) return a.score > b.score;
    else if (a.score == b.score) return a.name < b.name;
}

int main() {
    // 여기에 코드
    int N;
    cin >> N;
    vector<Student> v(N);

    for (Student& s : v) cin >> s.name >> s.score;

    sort(v.begin(), v.end(), cmp);

    for (Student s : v) cout << s.name << " " << s.score << '\n';

    return 0;
}
