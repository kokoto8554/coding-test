# C++ 코딩테스트 STL 정리: 반복문으로 짜던 걸 한 줄로

코딩테스트를 준비하면서 **반복문과 조건문으로 직접 짜 본 코드**를
**STL(표준 라이브러리)로 바꾸면 어떻게 되는지** 모아 둔 정리다.

> 순서는 항상 이렇게 한다.
> 1. 반복문과 조건문으로 직접 짜서 **원리를 이해한다**.
> 2. 같은 문제를 STL로 다시 풀어서 **손에 익힌다**.
>
> STL만 외우면 응용 문제에서 막히고, 반복문만 쓰면 시험 시간이 모자란다. 둘 다 필요하다.

(괄호 속 `3-06` 같은 번호는 내가 연습하며 이 내용을 처음 쓴 문제 번호다.)

---

## 0. 먼저 알아 둘 규칙: 헤더가 필요한가?

| 쓰는 모양 | 예 | 필요한 헤더 |
|---|---|---|
| `변수.함수()` (멤버 함수) | `v.size()`, `s.back()`, `v.push_back(x)` | 그 자료형의 헤더 (`<vector>`, `<string>`) |
| `함수(변수)` (독립 함수) | `max()`, `swap()`, `reverse()`, `sort()` | 대부분 **`<algorithm>`** |

- 점 없이 쓰는 함수를 쓰면 `#include <algorithm>`부터 떠올린다.
- 어떤 컴파일러에서는 `<iostream>`만으로도 `swap` 등이 우연히 된다. **채점 사이트에서는 에러가 날 수 있으니** 헤더를 꼭 직접 넣는다.

### 코테용 기본 틀
```cpp
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>   // max, min, swap, reverse, sort, max_element ...
#include <numeric>     // accumulate
using namespace std;

int main() {
    ios::sync_with_stdio(false);   // 입출력 빠르게 (아래 1번 참고)
    cin.tie(nullptr);

    // 여기에 코드

    return 0;
}
```

### `front()`/`back()` vs `begin()`/`end()`: 값이냐 위치냐

> ⭐ **`front()`는 값, `begin()`은 위치.** ⭐
> - `front()` / `back()` → 첫 칸 / 마지막 칸에 **들어 있는 값** → 바로 출력 가능
> - `begin()` / `end()` → 첫 칸 / **마지막 다음 칸**의 **위치** → STL 함수에 범위를 알려 줄 때 사용
> - 위치에서 값을 꺼내려면 앞에 `*`: `*s.begin() == s.front()`

```
s = "hello"
         h    e    l    l    o
         ↑                   ↑    ↑
     begin()              back()  end()
     front()                      (마지막 다음 칸: 비어 있음!)
```
| 함수 | 돌려주는 것 | 비유 | 쓰는 곳 |
|---|---|---|---|
| `s.front()` | 첫 칸의 **값** (`'h'`) | 상자 안의 물건 | 바로 출력하거나 비교 |
| `s.back()` | 마지막 칸의 **값** (`'o'`) | 상자 안의 물건 | 바로 출력하거나 비교 |
| `s.begin()` | 첫 칸의 **위치** | 첫 상자를 가리키는 손가락 | STL 함수에 범위 알려 주기 |
| `s.end()` | 마지막 **다음** 칸의 위치 | 줄 끝 바로 뒤를 가리키는 손가락 | STL 함수에 범위 알려 주기 |

- `cout << s.begin();`은 **컴파일 에러**가 난다. 위치(손가락)는 바로 출력할 수 없다.
- 위치 앞에 `*`를 붙이면 그 칸의 값을 꺼낸다. `*s.begin()`은 `s.front()`와 같다.
  그래서 `*max_element(...)`처럼 위치를 돌려주는 함수 앞에는 `*`를 붙인다.
- `end()`는 마지막 칸이 **아니다**. 마지막 칸의 값은 `back()`이다. `*s.end()`는 범위 밖이라 쓰면 안 된다.
- `sort`, `reverse`, `count`처럼 `(s.begin(), s.end())`를 넣는 건 "**여기부터 여기 전까지** 해 줘"라는 범위 표시다.

---

## 1. 입출력

### 입력이 많을 때: 입출력 속도 올리기
```cpp
ios::sync_with_stdio(false);
cin.tie(nullptr);
```
- `main` 시작 부분에 두 줄 넣으면 `cin`과 `cout`이 훨씬 빨라진다. 입력이 10만 개 이상이면 거의 필수다.
- ⚠️ 이 두 줄을 넣은 뒤에는 **`scanf`/`printf`와 섞어 쓰지 않는다**.

### 줄바꿈: `endl`보다 `"\n"`
```cpp
cout << x << endl;    // 느림 (줄을 바꿀 때마다 출력을 강제로 내보냄)
cout << x << "\n";    // 빠름 ✅
```
- 출력이 많은 문제에서는 `endl` 때문에 시간초과가 나기도 한다.

### 공백이 들어간 한 줄 받기: `getline` (4단계)
```cpp
string line;
getline(cin, line);          // "I love C" 전체
```
- `cin >> n;` 다음에 바로 `getline`을 쓰면 남은 줄바꿈 때문에 **빈 줄이 들어온다**.
  `cin.ignore();`로 남은 줄바꿈을 버린 뒤에 `getline` 한다.

---

## 2. 값 비교: `max`, `min` (2-02)

**반복문과 조건문으로 짜면**
```cpp
int bigger;
if (a > b) bigger = a;
else bigger = b;
```
**STL로 짜면**
```cpp
#include <algorithm>
int bigger = max(a, b);
int smaller = min(a, b);
int biggest = max({a, b, c});   // 세 개 이상은 { }로 묶는다
```
- ⚠️ `max(a, b)`는 **a와 b의 자료형이 같아야** 한다. `max(int, long long)`은 컴파일 에러가 난다.

---

## 3. vector 다루기

### 만들기: 개수를 알 때와 모를 때 (3-04, 3-05)
| 상황 | 선언 | 값 넣기 |
|---|---|---|
| 개수 N을 미리 앎 | `vector<int> a(N);` | `cin >> a[i];` |
| 개수를 모름 (끝 표시가 나올 때까지) | `vector<int> a;` | `cin >> x; a.push_back(x);` |

```cpp
vector<int> a(N);           // N칸, 모두 0
vector<int> b(N, -1);       // N칸, 모두 -1로 채움
vector<int> c = {3, 9, 1};  // 값을 직접 넣어서 만들기
```
- ⚠️ 빈 vector에 `a[i]`로 넣으면 **런타임 에러(139)**가 난다.

### 자주 쓰는 멤버 함수
```cpp
v.size();        // 칸 개수
v.empty();       // 비었으면 true
v.push_back(x);  // 뒤에 x 붙이기
v.pop_back();    // 맨 뒤 칸 빼기
v.front();       // 첫 칸 (= v[0])
v.back();        // 마지막 칸 (= v[v.size()-1])  (4-02)
v.clear();       // 전부 비우기
```
- ⚠️ 빈 vector에 `front()`, `back()`, `pop_back()`을 쓰면 안 된다.

### 범위 기반 for: 처음부터 끝까지 돌 때
**번호로 돌면**
```cpp
for (int i = 0; i < (int)v.size(); i++) {
    cout << v[i] << " ";
}
```
**범위 기반 for로 돌면**
```cpp
for (int x : v) {          // v의 값을 하나씩 x에 복사해서 꺼냄
    cout << x << " ";
}
for (int& x : v) {         // & 를 붙이면 v의 칸을 직접 바꿀 수 있음
    x *= 2;
}
```
- 번호(`i`)가 필요 없을 때 쓴다. 범위를 벗어날 일이 없어서 안전하다.
- `&`가 없으면 **복사본**을 바꾸는 것이라 v는 그대로다.
- string에도 똑같이 쓸 수 있다. `for (char c : s)`

### struct가 든 vector를 돌 때: `auto&` (5-03)
```cpp
for (auto& st : v) {                          // auto = 자료형(Student)을 알아서 정해 줌
    cout << st.name << " " << st.score << "\n";
}
```
- `auto`는 "자료형은 컴파일러가 알아서 정해" 라는 뜻이다. `Student& st`라고 써도 똑같다.
- struct처럼 큰 값은 `&`를 붙이면 **복사를 안 해서 더 빠르다.**
- 거꾸로 돌고 싶으면 먼저 `reverse(v.begin(), v.end());` (`<algorithm>` 필요)

### 2차원 vector (표 모양) 미리보기
```cpp
vector<vector<int>> g(R, vector<int>(C, 0));   // R행 C열, 모두 0
g[1][2] = 7;                                    // 1행 2열
```

---

## 4. 최댓값 / 최솟값 / 합

### 최댓값과 최솟값: `max_element`, `min_element` (3-02)
**반복문으로 짜면**
```cpp
int mx = v[0];                         // 0으로 시작하면 음수만 있을 때 틀린다!
for (int i = 1; i < (int)v.size(); i++) {
    if (v[i] > mx) mx = v[i];
}
```
**STL로 짜면**
```cpp
#include <algorithm>
int mx = *max_element(v.begin(), v.end());   // 앞에 * 꼭!
int mn = *min_element(v.begin(), v.end());
```
- `v.begin(), v.end()` = "처음부터 끝까지".
- 앞의 `*`는 "그 위치에 있는 **값**을 꺼내라"는 뜻이다. 빼면 컴파일 에러가 난다.

### 합: `accumulate`
**반복문으로 짜면**
```cpp
long long sum = 0;
for (int x : v) sum += x;
```
**STL로 짜면**
```cpp
#include <numeric>                                   // algorithm이 아니라 numeric!
long long sum = accumulate(v.begin(), v.end(), 0LL);
```
- 마지막 값은 **합의 시작값**이다.
- ⚠️ `0`이라고 쓰면 int로 더해져서 21억이 넘으면 틀린다. **`0LL`**(long long 0)로 쓰자.

### 특정 값 개수 세기: `count` (4-04)
**반복문으로 짜면**
```cpp
int cnt = 0;                               // 0으로 시작!
for (int i = 0; i < (int)s.size(); i++) {
    if (s[i] == 'a') cnt++;
}
```
**STL로 짜면**
```cpp
#include <algorithm>
int cnt = count(s.begin(), s.end(), 'a');      // "banana" → 3
int ones = count(v.begin(), v.end(), 1);       // vector에서 1의 개수
```
- 마지막 값이 **찾을 값**이다. string이면 글자 하나라서 작은따옴표 `'a'`를 쓴다.

---

## 5. 바꾸기 / 뒤집기 / 정렬

### 두 값 바꾸기: `swap` (3-06)
**직접 짜면**
```cpp
int tmp = v[0];
v[0] = v[N-1];
v[N-1] = tmp;
```
**STL로 짜면**
```cpp
#include <algorithm>
swap(v[0], v[N-1]);
```

### 뒤집기: `reverse` (4-03)
**반복문으로 짜면** (출력만 거꾸로)
```cpp
for (int i = (int)s.size() - 1; i >= 0; i--) cout << s[i];
```
**STL로 짜면** (s 자체가 뒤집힘)
```cpp
#include <algorithm>
reverse(s.begin(), s.end());
cout << s;
```
- 출력만 거꾸로 하면 될 때 → 반복문으로 충분하다.
- 뒤집은 결과를 **저장해서 다시 써야 할 때** → `reverse`.
- vector도 똑같다. `reverse(v.begin(), v.end());`

### 정렬: `sort` (6단계 미리보기)
```cpp
#include <algorithm>
sort(v.begin(), v.end());                      // 오름차순: 1 2 5 8
sort(v.begin(), v.end(), greater<int>());      // 내림차순: 8 5 2 1
sort(s.begin(), s.end());                      // 문자열 글자도 정렬 가능
```
- 직접 정렬을 짜는 일은 코테에서 거의 없다. 대부분 `sort`를 쓴다.

### 같으면 원래 순서 유지: `stable_sort` (7-02)
```cpp
#include <algorithm>
stable_sort(v.begin(), v.end(), [](const Member& a, const Member& b) {
    return a.age < b.age;          // 나이만 비교하면 끝
});
```
- `sort`는 비교 결과가 같은 것끼리 **순서가 뒤섞일 수 있다**.
- `stable_sort`는 같은 것끼리 **입력 순서를 그대로 지켜 준다**. 그래서 idx 칸이 필요 없다.
- 사용법은 `sort`와 똑같고 이름만 다르다.
- idx 칸 방법도 꼭 알아 둘 것: "입력 순서대로 다시 출력"(7-05 등수 매기기 같은 문제)에서는 idx가 꼭 필요하다.

### 중복 지우기: `unique` + `erase` (7-04)
```cpp
#include <algorithm>
sort(v.begin(), v.end());                       // 1) 먼저 정렬해서 같은 것끼리 붙여 놓고
v.erase(unique(v.begin(), v.end()), v.end());   // 2) 붙어 있는 중복을 지운다
// {3, 1, 3, 2, 1} → 정렬 {1, 1, 2, 3, 3} → {1, 2, 3}
```
- `unique`는 **바로 옆에 붙어 있는** 중복만 찾는다. 그래서 반드시 **정렬 먼저**.
- `unique`만 쓰면 크기가 안 줄어든다. 뒤에 남은 쓰레기 칸을 `erase`로 잘라 내야 진짜로 지워진다.
- 람다로 정렬했다면, 같은 값끼리는 결국 붙어 있으므로 그대로 `unique`를 써도 된다.

---

## 6. string 다루기

### 기본
```cpp
s.size();               // 글자 수 (s.length()도 같음)
s.front();  s.back();   // 첫 글자, 마지막 글자 (4-02)
s += "!";               // 뒤에 붙이기
s + t;                  // 두 문자열 이어 붙인 새 문자열
s == "abc";             // 같은지 비교
s < t;                  // 사전 순 비교 ("apple" < "banana" 는 true)
```

### 일부 잘라 내기 / 찾기
```cpp
string s = "Hello World";
s.substr(6, 5);    // 6번 칸부터 5글자 → "World"
s.substr(6);       // 6번 칸부터 끝까지 → "World"
s.find("World");   // 처음 나오는 위치 → 6
if (s.find("xyz") == string::npos) { /* 못 찾음 */ }
```
- `find`가 못 찾으면 `-1`이 아니라 **`string::npos`**를 돌려준다.

### 숫자 ↔ 문자열
```cpp
to_string(123);     // 123 → "123"
stoi("456");        // "456" → 456  (long long은 stoll)
'7' - '0';          // 글자 '7' → 숫자 7  (글자 하나일 때)
```

### 글자 하나 검사 / 바꾸기: `<cctype>`
```cpp
#include <cctype>
isdigit(c);   // 숫자인가?      '7' → true
isalpha(c);   // 알파벳인가?
isupper(c);   // 대문자인가?    islower(c)는 소문자
toupper(c);   // 대문자로       'a' → 'A'
tolower(c);   // 소문자로
```
- `toupper`는 int를 돌려준다. 바로 출력하면 숫자가 나오니 `(char)toupper(c)`로 쓰거나 `char` 변수에 담는다.

### char와 string 구분
| | 따옴표 | 예 |
|---|---|---|
| `char` (글자 하나) | 작은따옴표 `' '` | `'a'`, `' '` |
| `string` (글자 여러 개) | 큰따옴표 `" "` | `"apple"`, `"a"` |
- `s[i]`는 char다. `s[i] == 'a'` ✅, `s[i] == "a"` ❌ (컴파일 에러)

---

## 7. 꼭 챙길 습관 체크리스트

### 코드 쓸 때
- [ ] **세는 변수와 합 변수는 0으로 시작**: `int cnt = 0;` (3-07)
  컴파일러 경고 `may be used uninitialized`는 바로 이 실수다.
- [ ] **합이나 곱이 커질 수 있으면 `long long`** (3-04-1). int는 약 21억까지만 담는다.
- [ ] **최댓값은 첫 칸으로 시작**: `int mx = v[0];`. 0으로 시작하면 음수만 있을 때 틀린다.
- [ ] **마지막 칸은 `size()-1`**. `v[v.size()]`는 범위 밖이다.
- [ ] `for`에서 `size()`와 비교할 때는 `(int)v.size()`로 쓴다. 경고를 막고, `size()-1`이 이상한 큰 수가 되는 것도 막는다.
- [ ] 점 없이 쓰는 함수(`sort`, `swap`, `max` ...)를 쓰면 `#include <algorithm>`을 넣는다.

### 제출 전에
- [ ] **출력 형식 다시 보기**: 공백 구분인가 줄바꿈인가? 글자 사이에 공백이 있나 없나?
  (내가 가장 자주 틀린 부분: 1-03, 3-01, 3-04-1)
- [ ] **확인용 출력 지우기**: 중간에 찍어 본 `cout`이 남아 있으면 오답이다. (3-07)
- [ ] **컴파일러 경고 읽기**: 경고는 에러가 아니라 컴파일은 되지만, 대부분 진짜 버그를 알려 준다. `-Wall` 옵션으로 컴파일한다.
- [ ] **경계값 직접 넣어 보기**: N=1, 0, 음수, 모두 같은 값, 가장 큰 값.

---

## 앞으로 추가할 것
- 4단계 남은 문제(공백 처리)를 풀고 나면 거기에 맞는 STL
- 5단계 struct(남은 문제), 6단계 sort를 하면서 배우는 것들
