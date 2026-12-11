#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// 여기에 struct 만들기
struct Member {
    int age;
    string name;
    int idx;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 여기에 코드
    int N;
    cin >> N;
    vector<Member> v(N);

    for (int i = 0 ; i < N; i++) 
    {
        cin >> v[i].age >> v[i].name;
        v[i].idx = i;
    }
    sort(v.begin(), v.end(), [](const Member& a, const Member& b){
        if (a.age != b.age) return a.age < b.age;
        return a.idx < b.idx;
    });

    for (Member m : v) cout << m.age << " " << m.name << '\n';
    return 0;
}
