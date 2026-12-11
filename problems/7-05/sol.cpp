#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// 여기에 struct 만들기
struct Student{
    int score;
    int idx;
    int rank;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<Student> v(N);


    // 여기에 코드

    for (int i = 0 ; i < N ; i++)
    {
        cin >> v[i].score;
        v[i].idx = i;
    }
    sort(v.begin(), v.end(), [](const Student& a, const Student& b){
        return a.score > b.score;
    });

    for (int i = 0; i < N; i++)
    {
        if(i != 0 && v[i].score == v[i-1].score) v[i].rank = v[i-1].rank;
        else v[i].rank = i + 1; 
    }

    sort(v.begin(), v.end(), [](const Student& a, const Student& b){
        return a.idx < b.idx;
    });

    for (const Student& s : v) cout << s.rank << " ";


    return 0;
}
