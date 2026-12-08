# 6단계: sort (정렬)

## 1. sort가 뭘까?
**작은 것부터 큰 것 순서로 줄 세워 주는 함수**다.
직접 정렬을 짜는 일(버블 정렬 등)은 코테에서 거의 없다. 대부분 `sort` 한 줄로 끝낸다.
```
정렬 전:  5 2 8 1
정렬 후:  1 2 5 8
```

## 2. 기본 사용법 (오름차순)
```cpp
#include <iostream>
#include <vector>
#include <algorithm>   // ← sort는 여기에 있다! (자주 빠뜨리는 것)
using namespace std;

int main() {
    vector<int> v = {5, 2, 8, 1};
    sort(v.begin(), v.end());          // "처음부터 끝까지" 정렬
    for (int i = 0; i < (int)v.size(); i++) {
        cout << v[i] << " ";
    }
    return 0;
}
```
출력: `1 2 5 8`

- `sort`는 **점 없이 쓰는 독립 함수**다 → `#include <algorithm>` 필요 (reverse, count와 같다)
- `(v.begin(), v.end())` = "**여기부터 여기 전까지** 정렬해 줘" (reverse와 똑같은 모양)

## 3. 내림차순 (큰 것부터)
```cpp
sort(v.begin(), v.end(), greater<int>());   // 8 5 2 1
```
`greater<int>()` = "큰 게 앞으로". **끝에 `()` 까지** 써야 한다.

다른 방법: 오름차순으로 정렬한 뒤 `reverse(v.begin(), v.end());` 해도 같다.

## 4. string도 정렬된다
string은 글자들이 줄 서 있는 것이라 그대로 정렬할 수 있다.
```cpp
string s = "banana";
sort(s.begin(), s.end());   // "aaabnn" (알파벳 순)
```
`vector<string>`도 정렬하면 **사전 순**(a → z)이 된다.

## 5. ⭐ struct 정렬: 비교 함수 만들기 (코테 핵심!)
`vector<Student>`는 그냥 `sort` 하면 **컴파일 에러**가 난다.
컴퓨터는 학생 두 명 중 누가 앞인지 모른다 → **"누가 앞인지" 알려주는 함수**를 직접 만든다.

```cpp
struct Student {
    string name;
    int score;
};

// a가 b보다 앞에 와야 하면 true
bool cmp(Student a, Student b) {
    return a.score > b.score;      // 점수 큰 사람이 앞 → 내림차순
}

int main() {
    ...
    sort(v.begin(), v.end(), cmp);  // cmp에는 () 를 붙이지 않는다!
}
```
읽는 법: "**a가 앞에 오는 조건**은 a의 점수가 b보다 클 때"

| 원하는 순서 | 비교 함수 return |
|---|---|
| 점수 낮은 순 | `a.score < b.score` |
| 점수 높은 순 | `a.score > b.score` |
| 이름 사전 순 | `a.name < b.name` |

### Q. `bool`은 뭐고, return은 어떻게 되는 거야?
- `bool` = `true`(참) / `false`(거짓)만 담는 자료형. `bool cmp` = true/false를 돌려주는 함수.
- `a.score > b.score` 같은 비교식은 그 자체가 true/false 값이라 `if` 없이 바로 return 할 수 있다.
```cpp
return a.score > b.score;
// 위 한 줄 == 아래 두 줄
if (a.score > b.score) return true;
else return false;
```
- cmp는 "**a가 b보다 앞에 와야 해?**" 에 예/아니오로 대답하는 함수다.

### Q. 왜 `sort(..., cmp())`가 아니라 `cmp`야?
- `cmp()` = 지금 당장 실행 → 비교할 a, b가 없어서 컴파일 에러.
- `cmp` = 함수를 sort에게 **건네주기만** 함. sort가 정렬하면서 `cmp(학생1, 학생2)`를 **알아서 여러 번** 부른다.
- 비유: 심판을 sort에게 소개만 해 주면, 대결이 있을 때마다 sort가 심판을 부른다.
- C의 `qsort(arr, n, sizeof(int), compare);` 에서 `compare`에 `()`를 안 붙인 것과 같은 원리.

### Q. 그럼 `greater<int>()`는 왜 `()`를 붙여? 세 번째 인자가 뭔데?
- sort의 세 번째 인자 = **심판(정렬 규칙)**. 안 쓰면 기본 심판 "작은 게 앞" → 오름차순.
- `cmp` = 내가 만든 **함수**, 이미 존재 → 이름만 넘긴다.
- `greater<int>` = 함수가 아니라 **struct 같은 설계도**(Student처럼) → `()`로 심판 물건을 **만들어서** 넘긴다.
```cpp
Student s;        // 설계도로 학생 만들기
greater<int>()    // 설계도로 심판 만들기  (여기서 ()는 실행이 아니라 "만들기")
```

### Q. struct도 for로 한 번에 받을 수 있어?
```cpp
for (Student& s : v) cin >> s.name >> s.score;   // 입력: & 꼭!
for (Student s : v) cout << s.name << " " << s.score << '\n';   // 출력: & 없어도 됨
```
- 단, `cin >> s;` 처럼 통째로는 안 된다 → 칸마다 따로 받는다.

### Q. `sort(v.score.begin(), v.score.end())` 는 안 돼?
- `v.score`는 없다. score는 v가 아니라 **상자 하나하나(`v[i].score`)** 안에 있다.
- 점수만 따로 `vector<int>`로 정렬하면 **이름과 짝이 깨진다** (Kim 95 ❌).
- 그래서 **상자 통째로 정렬하고, 기준은 cmp 안에서 정한다**.

### Q. begin()과 end()는 어떻게 흘러가? vector에서만 써?
```
v =  [ 5 ][ 2 ][ 8 ][ 1 ]
       ↑                  ↑
    begin()             end()  ← 마지막 칸 "다음" 자리 (i < N 의 N처럼 포함 안 됨)
```
- 둘 다 **위치**(C의 포인터와 비슷). `sort(arr, arr + N)` 처럼 일반 배열도 된다.
- 일부만: `sort(v.begin(), v.begin() + 3)` → 앞 3칸만.
- vector, string, 배열 모두 OK. reverse, count, max_element도 같은 `(시작, 끝)` 모양.

### Q. 심판(cmp)을 넣으면 어떻게 흘러가?
cmp 안에 출력을 넣고 실제로 돌려본 결과 (Kim 80, Lee 95, Park 70):
```
cmp(Lee 95, Kim 80)  -> true    → Lee를 Kim 앞으로
cmp(Park 70, Lee 95) -> false   → Park은 Lee 앞 아님
cmp(Park 70, Kim 80) -> false   → Kim 앞도 아님 → 그 자리 그대로
결과: Lee 95, Kim 80, Park 70
```
- **sort** = 누구랑 누구를 비교할지 정하고 칸을 옮긴다.
- **cmp** = "a가 앞이야?"에 true/false로 **판정만** 한다.

## 6. 동점이면? (조건 두 개)
"점수 높은 순, **점수가 같으면 이름 사전 순**" → 먼저 같은지 확인한다.
```cpp
bool cmp(Student a, Student b) {
    if (a.score != b.score) return a.score > b.score;  // 점수가 다르면 점수로
    return a.name < b.name;                             // 같으면 이름으로
}
```
코테 정렬 문제는 거의 다 이 모양이다. **"다르면 첫 기준, 같으면 다음 기준"**.

## 7. 자주 하는 실수
| 실수 | 결과 | 고치기 |
|---|---|---|
| `#include <algorithm>` 없음 | `'sort' was not declared` | 추가 |
| `sort(v)` | 컴파일 에러 | `sort(v.begin(), v.end())` |
| `greater<int>` 끝에 `()` 없음 | 컴파일 에러 | `greater<int>()` |
| `sort(..., cmp())` 처럼 cmp에 `()` | 컴파일 에러 | `cmp` 이름만 |
| 비교 함수에 `<=`, `>=` 사용 | 가끔 프로그램이 죽음 | **`<`, `>` 만** 쓰기 |
| cmp를 main **아래**에 씀 | `'cmp' was not declared` | struct처럼 main **위**에 |
| 입력 받기 **전에** sort | 정렬이 안 됨 | 입력 다 받고 sort |
