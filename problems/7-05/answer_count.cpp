#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> score(N);
    int cnt[101] = {0};                 // cnt[s] = s점 받은 사람 수
    for (int& s : score) {
        cin >> s;
        cnt[s]++;
    }

    int rankOf[101];                    // rankOf[s] = s점의 등수
    int higher = 0;                     // 나보다 점수 높은 사람 수
    for (int s = 100; s >= 0; s--) {
        rankOf[s] = higher + 1;
        higher += cnt[s];
    }

    for (int s : score) cout << rankOf[s] << " ";
    return 0;
}
