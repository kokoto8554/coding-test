# 4단계: string (문자열)

## 1. string이 뭘까?
`string`은 **글자(char)를 줄지어 담는 상자**다. vector<char>와 아주 비슷하다고 생각하면 된다.
```
s = "hello"
번호:  [0] [1] [2] [3] [4]
글자:   h   e   l   l   o
```
- 번호는 vector처럼 **0부터 시작**한다. 마지막 글자는 `s[s.size()-1]`이다.

## 2. 기본 사용법
```cpp
#include <iostream>
#include <string>          // string 쓰려면 넣어 두기
using namespace std;

int main() {
    string s;
    cin >> s;                       // 단어 하나 입력 (공백 전까지)

    cout << s << "\n";              // 통째로 출력
    cout << s.size() << "\n";       // 글자 수 (s.length()도 같음)
    cout << s[0] << "\n";           // 첫 글자

    for (int i = 0; i < (int)s.size(); i++) {
        cout << s[i] << " ";        // 한 글자씩 출력
    }
    return 0;
}
```
입력 `hello` → 출력
```
hello
5
h
h e l l o
```

## 3. char(글자 하나) vs string(글자 여러 개)
| | 따옴표 | 예 |
|---|---|---|
| `char` (글자 하나) | **작은따옴표** `' '` | `'a'`, `'Z'`, `' '`(공백) |
| `string` (글자 여러 개) | **큰따옴표** `" "` | `"apple"`, `"a"` |

- `s[i]`는 **char**다. 그래서 비교할 때는 작은따옴표를 쓴다.
```cpp
if (s[i] == 'a') cnt++;     // ✅ 글자 하나와 비교
if (s[i] == "a") cnt++;     // ❌ 컴파일 에러: char와 string 비교
```

## 4. 자주 쓰는 패턴
### 특정 글자 세기
```cpp
int cnt = 0;                        // 0으로 시작! (3-07에서 배운 것)
for (int i = 0; i < (int)s.size(); i++) {
    if (s[i] == 'a') cnt++;
}
```

### 거꾸로 출력
```cpp
for (int i = (int)s.size() - 1; i >= 0; i--) {
    cout << s[i];                   // 글자 사이엔 공백 없이
}
```

### 첫 글자 / 마지막 글자: `front()`는 값, `begin()`은 위치
```cpp
cout << s.front();   // 'h' (첫 칸의 값)       = s[0]
cout << s.back();    // 'o' (마지막 칸의 값)   = s[s.size()-1]
// s.begin(), s.end()는 "위치"라서 바로 출력 못 함 → 컴파일 에러
// reverse(s.begin(), s.end()) 처럼 STL 함수에 "처음부터 끝까지" 범위를 알려 줄 때 쓴다
// end()는 마지막 칸이 아니라 "마지막 다음 칸"이다!
```
- 자세한 그림은 [STL-정리.md](STL-정리.md)의 "값이냐 위치냐" 참고.

### 문자열 붙이기
```cpp
string a = "ab", b = "cd";
string c = a + b;                   // "abcd"
c += "!";                           // "abcd!"
```

### 공백이 들어간 한 줄 통째로 받기: getline
```cpp
string line;
getline(cin, line);                 // "I love C" 전체가 들어온다
```
- `cin >> s`는 **공백에서 멈춘다**. 입력이 `I love C`이면 `s`에는 `"I"`만 들어간다.

## 5. 자주 하는 실수
1. `s[i] == "a"`처럼 **글자 하나를 큰따옴표로 비교** → 컴파일 에러. 글자 하나는 `'a'`.
2. 문장(공백 포함)을 `cin >> s`로 받음 → 첫 단어만 들어온다. 이럴 땐 `getline`.
3. `cin >> n;` 다음에 바로 `getline` → 줄바꿈이 남아 있어서 **빈 줄이 들어온다**.
   `cin >> n; cin.ignore();` 처럼 남은 줄바꿈을 버린 뒤 `getline` 한다.
4. 마지막 글자를 `s[s.size()]`로 접근 → 범위 밖이다! 마지막은 `s[s.size()-1]`.
5. `for (int i = 0; i < s.size(); i++)`에서 경고가 날 수 있다 (`int`와 `size()` 비교).
   `(int)s.size()`로 쓰면 깔끔하다.
