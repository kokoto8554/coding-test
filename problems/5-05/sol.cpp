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
    int N, cutline;
    cin >> N >> cutline;
    vector<Student> v(N);
    int cnt = 0;

    for (int i = 0; i < N; i++)
    {
        cin >> v[i].name >> v[i].score;
        if (v[i].score >= cutline) 
        {
            cout << v[i].name << '\n';
            cnt++;
        }
    }

    cout << cnt << '\n'; 




    return 0;
}
