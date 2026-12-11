#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Student {
    int score;
    int idx;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<Student> v(N);
    for (int i = 0; i < N; i++) {
        cin >> v[i].score;
        v[i].idx = i;
    }

    sort(v.begin(), v.end(), [](const Student& a, const Student& b) {
        return a.score > b.score;
    });

    vector<int> rank(N);
    int r = 0;                                   // 방금 계산한 등수
    for (int i = 0; i < N; i++) {
        if (i == 0 || v[i].score != v[i-1].score) r = i + 1;
        rank[v[i].idx] = r;                      // 원래 자리에 저장
    }

    for (int i = 0; i < N; i++) cout << rank[i] << " ";
    return 0;
}
