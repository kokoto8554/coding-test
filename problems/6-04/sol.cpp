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
    return a.score > b.score;
}

int main() {
    // 여기에 코드
    int N;
    cin >> N;
    vector<Student> v(N);
    
    for (int i = 0; i < N; i++)
    {
        cin >> v[i].name >> v[i].score;
    }

    sort(v.begin(), v.end(), cmp);

    for (int i = 0; i < N; i++)
    {
        cout << v[i].name << " " << v[i].score << '\n';
    }

    return 0;
}
