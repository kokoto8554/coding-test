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

int main() {
    // 여기에 코드
    int N;
    cin >> N;
    vector<Student> v(N);

    for (int i = 0 ; i < N; i++)
    {
        cin >> v[i].name >> v[i].score;
    }

    int mx = v[0].score;
    int idx = 0;

    for (int i = 1; i < N; i++)
    {
        if (mx < v[i].score) 
        {
            mx = v[i].score;
            idx = i;
        }
    }

    cout << v[idx].name; 


    return 0;
}
