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
    int N;
    cin >> N;
    vector<Student> v(N);

    for (int i = 0; i < N; i++)
    {
        cin >> v[i].name >> v[i].score;
    }

    for (int i = N-1; i >= 0 ; i--)
    {
        cout << v[i].name << " " << v[i].score << "\n";
    }
    return 0;
}
