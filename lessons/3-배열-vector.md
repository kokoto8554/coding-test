# 3단계: 배열 / vector

## 1. 왜 필요할까?
변수 하나에는 값 하나만 담을 수 있다. 수가 100개라면 `a1, a2, ..., a100`을 만들 수 없으니
**같은 종류의 값을 줄지어 담는 상자**를 쓴다. 그게 배열과 vector다.

## 2. vector 기본 (코테에서는 vector를 주로 쓴다)
```cpp
#include <iostream>
#include <vector>          // vector 쓰려면 꼭 필요!
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);      // int 상자 n칸 만들기 (모두 0으로 시작)

    for (int i = 0; i < n; i++) {
        cin >> a[i];       // i번째 칸에 입력받기
    }

    for (int i = 0; i < n; i++) {
        cout << a[i] << " ";   // 차례대로 출력
    }
    return 0;
}
```
- `vector<int> a(n);` : "int를 담는 상자 n칸짜리 a"
- `a[i]` : i번째 칸. **번호는 0부터 시작!** n칸이면 `a[0]` ~ `a[n-1]`
- `a.size()` : 칸 개수

### 칸 번호 그림 (n = 4)
```
번호:  [0] [1] [2] [3]
값  :   3  -1  10   5
```

## 3. 자주 쓰는 패턴
### 거꾸로 돌기
```cpp
for (int i = n - 1; i >= 0; i--) {   // 마지막 칸 n-1부터 0까지
    cout << a[i] << " ";
}
```

### 최댓값 찾기
```cpp
int mx = a[0];                 // 첫 칸을 일단 최댓값으로
for (int i = 1; i < n; i++) {
    if (a[i] > mx) mx = a[i];
}
```
- `mx = 0`으로 시작하면 안 된다! 모든 수가 음수면 0이 나와버린다.

### 개수를 모를 때: push_back (뒤에 하나씩 붙이기)
```cpp
vector<int> v;                 // 빈 상자 (0칸)
int x;
while (true) {
    cin >> x;
    if (x == 0) break;         // 0이면 그만
    v.push_back(x);            // 맨 뒤에 x 추가 → 칸이 1개 늘어남
}
cout << v.size();              // 몇 개 들어왔는지
```

## 4. C 스타일 배열 (참고)
```cpp
int a[100];       // 크기가 고정된 100칸 배열
```
- 크기를 미리 정해야 한다. 코테에서는 크기를 입력으로 받으니 **vector가 편하다.**

## 5. 자주 하는 실수
| 실수 | 결과 |
|---|---|
| `#include <vector>` 빼먹음 | 컴파일 에러 |
| `vector<int> a;` 로 만들고 `cin >> a[i]` | 0칸 상자에 넣으려 해서 **프로그램이 죽음** → `a(n)`으로 만들거나 `push_back` 사용 |
| `i <= n` 으로 반복 | `a[n]`은 없는 칸 → 엉뚱한 값/에러. **`i < n`** |
| `vector<int> a(n);` 를 `cin >> n` **보다 먼저** 씀 | n이 정해지기 전이라 크기가 이상해짐 |
| 최댓값을 0으로 시작 | 음수만 있을 때 오답 |
